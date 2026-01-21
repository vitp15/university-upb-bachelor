// SPDX-License-Identifier: BSD-3-Clause

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/sendfile.h>
#include <sys/eventfd.h>
#include <libaio.h>
#include <errno.h>

#include "aws.h"
#include "utils/util.h"
#include "utils/debug.h"
#include "utils/sock_util.h"
#include "utils/w_epoll.h"

/* server socket file descriptor */
static int listenfd;

/* epoll file descriptor */
static int epollfd;

// function executed by http_parser_execute on_path
static int aws_on_path_cb(http_parser *p, const char *buf, size_t len) {
	struct connection *conn = (struct connection *)p->data;
	memcpy(conn->request_path, buf, len);
	conn->request_path[len] = '\0';
	conn->have_path = 1;
	return 0;
}

static void connection_prepare_send_reply_header(struct connection *conn) {
	conn->state = STATE_SENDING_HEADER;
}

static void connection_prepare_send_404(struct connection *conn) {
	conn->state = STATE_SENDING_404;
}

static enum resource_type connection_get_resource_type(struct connection *conn) {
	return conn->res_type;
}

// allocate memory for a conection with sokfd
struct connection *connection_create(int sockfd) {
	struct connection *conn = calloc(1, sizeof(struct connection));
	conn->sockfd = sockfd;
	return conn;
}

// start to read data asyncronly (BUFSIZE if remaining size is bigger or remaining size)
void connection_start_async_io(struct connection *conn) {
	conn->ctx = 0;
	io_setup(1, &conn->ctx);
	if (conn->file_size - conn->file_pos < BUFSIZ) {
		conn->send_len = conn->file_size - conn->file_pos;
	} else {
		conn->send_len = BUFSIZ;
	}
	io_prep_pread(&conn->iocb, conn->fd, conn->send_buffer, conn->send_len, conn->file_pos);
	conn->piocb[0] = &conn->iocb;
	io_submit(conn->ctx, 1, conn->piocb);
}

// remove a connection from epoll and free memory used for them
void connection_remove(struct connection *conn) {
	dlog(LOG_DEBUG, "Close connection %d\n", conn->sockfd);
	int rc = w_epoll_remove_ptr(epollfd, conn->sockfd, conn);
	DIE(rc < 0, "w_epoll_remove_ptr");
	close(conn->sockfd);
	if (conn->fd) {
		close(conn->fd);
	}
	conn->state = STATE_CONNECTION_CLOSED;
	free(conn);
}

void handle_new_connection(void) {
	static int sockfd;
	socklen_t addrlen = sizeof(struct sockaddr_in);
	struct sockaddr_in addr;
	struct connection *conn;
	int rc;

	sockfd = accept(listenfd, (SSA *) &addr, &addrlen);
	DIE(sockfd < 0, "accept");
	dlog(LOG_ERR, "Accepted connection from: %s:%d\n",
		inet_ntoa(addr.sin_addr), ntohs(addr.sin_port));

	fcntl(sockfd, F_SETFL, O_NONBLOCK); 

	conn = connection_create(sockfd);

	rc = w_epoll_add_ptr_in(epollfd, sockfd, conn);
	DIE(rc < 0, "w_epoll_add_in");

	http_parser_init(&conn->request_parser, HTTP_REQUEST);
	conn->request_parser.data = conn;
} 

// recive data from connection
void receive_data(struct connection *conn) {
	char *final = NULL;
	while (!(final = strstr(conn->recv_buffer, "\r\n\r\n"))) {
		ssize_t bytes_recv;
		char buffer[BUFSIZ] = {0};
		bytes_recv = recv(conn->sockfd, buffer, BUFSIZ, 0);
		if (bytes_recv < 0) {
			dlog(LOG_ERR, "Error in communication\n");
			exit(1);
		}
		conn->recv_len += bytes_recv;
		if (conn->recv_len == 0) {
			conn->state = STATE_CONNECTION_CLOSED;
			return;
		}
		strcat(conn->recv_buffer, buffer);
	}
	final[4] = 0;
	conn->recv_len = strlen(conn->recv_buffer);
	dlog(LOG_DEBUG, "Received message\n");
	conn->state = STATE_REQUEST_RECEIVED;
	parse_header(conn);
}

// open file to read from them
int connection_open_file(struct connection *conn) {
	FILE *file = fopen(conn->filename, "r");
	if (access(conn->filename, F_OK) != 0) {
		dlog(LOG_DEBUG, "Faile not exist %s\n", conn->filename);
		connection_prepare_send_404(conn);
		return -1;
	}
	conn->fd = file->_fileno;
	struct stat buf;
	fstat(conn->fd, &buf);
	conn->file_size = buf.st_size;
	return 0;
}

// wait io events to read and then send data readed
void connection_complete_async_io(struct connection *conn) {
	struct io_event events[1];
	io_getevents(conn->ctx, 1, 1, events, NULL);
	connection_send_data(conn);
}

int parse_header(struct connection *conn) {
	http_parser_settings settings_on_path = {
		.on_message_begin = 0,
		.on_header_field = 0,
		.on_header_value = 0,
		.on_path = aws_on_path_cb,
		.on_url = 0,
		.on_fragment = 0,
		.on_query_string = 0,
		.on_body = 0,
		.on_headers_complete = 0,
		.on_message_complete = 0
	};
	dlog(LOG_DEBUG, "Executing http\n");
	http_parser_execute(&conn->request_parser, &settings_on_path, conn->recv_buffer, conn->recv_len);
	strcpy(conn->filename, &conn->request_path[1]);
	if (!strncmp("static", conn->filename, 6)) {
		conn->res_type = RESOURCE_TYPE_STATIC;
	} else if (!strncmp("dynamic", conn->filename, 7)) {
		conn->res_type = RESOURCE_TYPE_DYNAMIC;
	} else {
		conn->res_type =  RESOURCE_TYPE_NONE;
	}
	return 0;
}

// send static file
enum connection_state connection_send_static(struct connection *conn) {
	off_t offset = 0;
	while (conn->send_len < conn->file_size) {
		ssize_t result = sendfile(conn->sockfd, conn->fd, &offset, conn->file_size - conn->send_len);
		if (result == -1) {
			if (errno == EAGAIN || errno == EWOULDBLOCK) {
				continue;
			} else {
				ERR("Unexpected error\n");
				exit(1);
			}	
		}
		conn->send_len += result;
	}
	return STATE_DATA_SENT;
}

// send data readed
int connection_send_data(struct connection *conn) {
	conn->file_pos += conn->send_len;
	if (conn->file_size - conn->file_pos > 0) {
		int rc = w_epoll_update_ptr_inout(epollfd, conn->sockfd, conn);
		DIE(rc < 0, "w_epoll_add_ptr_inout");
	} else {
		conn->state = STATE_DATA_SENT;
	}
	while (conn->send_len - conn->send_pos > 0) {
		int sent = send(conn->sockfd, &conn->send_buffer[conn->send_pos], conn->send_len - conn->send_pos, 0);
		if (sent == -1) {
			ERR("Unexpected error\n");
			exit(1);
		}
		conn->send_pos += sent;
	}
	conn->send_pos = 0;
	return conn->send_len;
}

// send dynamic data
int connection_send_dynamic(struct connection *conn) {
	if (conn->state != STATE_SENDING_DATA) {
		conn->state = STATE_SENDING_DATA;
	}
	connection_start_async_io(conn);
	connection_complete_async_io(conn);
	return 0;
}

void handle_input(struct connection *conn) {
	switch (conn->state) {
		case STATE_REQUEST_RECEIVED:
			dlog(LOG_DEBUG, "Ready to send header from %d\n", conn->sockfd);
			connection_prepare_send_reply_header(conn);
			int rc = w_epoll_update_ptr_inout(epollfd, conn->sockfd, conn);
			DIE(rc < 0, "w_epoll_add_ptr_inout");
			break;
		case STATE_SENDING_404:
			dlog(LOG_DEBUG, "Ready to send 404 from %d\n", conn->sockfd);
			char *header = "HTTP/1.1 404 Not Found\r\nContent-Type: application/octet-stream\r\n"
                   "Content-Length: 0\r\nConnection: close\r\n\r\n";
			while (strlen(header) - conn->send_pos > 0) {
				int sent = send(conn->sockfd, &header[conn->send_pos], strlen(header) - conn->send_pos, 0);
				if (sent == -1) {
					ERR("Unexpected error\n");
					exit(1);
				}
				conn->send_pos += sent;
			}
			conn->send_pos = 0;
			dlog(LOG_DEBUG, "404 send\n");
			conn->state = STATE_404_SENT;
			break;
		default:
			printf("shouldn't get here %d\n", conn->state);
			break;
	}
}

void handle_output(struct connection *conn) {
	switch (conn->state) {
		case STATE_SENDING_HEADER:
			dlog(LOG_DEBUG, "Sending header to %d\n", conn->sockfd);
			char header[1024] = {0};
    		sprintf(header, "HTTP/1.1 200 OK\r\nContent-Length: %lld\r\n"
                    "Content-Type: application/octet-stream\r\n\r\n", (long long)conn->file_size);
			while (strlen(header) - conn->send_pos > 0) {
				int sent = send(conn->sockfd, &header[conn->send_pos], strlen(header) - conn->send_pos, 0);
				if (sent == -1) {
					ERR("Unexpected error\n");
					exit(1);
				}
				conn->send_pos += sent;
			}
			conn->send_pos = 0;
			conn->state = STATE_HEADER_SENT;
			break;
		case STATE_HEADER_SENT:
		case STATE_SENDING_DATA:
			if (connection_get_resource_type(conn) == RESOURCE_TYPE_STATIC) {
				dlog(LOG_DEBUG, "Sending static data to %d\n", conn->sockfd);
				conn->state = connection_send_static(conn);
			} else if (connection_get_resource_type(conn) == RESOURCE_TYPE_DYNAMIC) {
				if (conn->file_pos == 0) {
					dlog(LOG_DEBUG, "Sending dynamic data to %d\n", conn->sockfd);
				}
				connection_send_dynamic(conn);
			}
			break;
		default:
			ERR("Unexpected state\n");
			exit(1);
	}
}

void handle_client(uint32_t event, struct connection *conn) {
	if (event & EPOLLOUT) {
		handle_output(conn);
	} else if (event & EPOLLIN) {
		dlog(LOG_DEBUG, "New message from %d\n", conn->sockfd);
		receive_data(conn);
		if (conn->state == STATE_CONNECTION_CLOSED) {
			connection_remove(conn);
			return;
		}
		connection_open_file(conn);
		handle_input(conn);
	}

	if (conn->state == STATE_INITIAL || conn->state == STATE_DATA_SENT
		|| conn->state == STATE_404_SENT) {
		connection_remove(conn);
	}
}

int main(void) {
	int rc;

	epollfd = w_epoll_create();
	DIE(epollfd < 0, "w_epoll_create");

	listenfd = tcp_create_listener(AWS_LISTEN_PORT, DEFAULT_LISTEN_BACKLOG);
	DIE(listenfd < 0, "tcp_create_listener");

	rc = w_epoll_add_fd_in(epollfd, listenfd);
	DIE(rc < 0, "w_epoll_add_fd_in");

	dlog(LOG_INFO, "Server waiting for connections on port %d\n", AWS_LISTEN_PORT);

	while (1) {
		struct epoll_event rev;

		rc = w_epoll_wait_infinite(epollfd, &rev);
		DIE(rc < 0, "w_epoll_wait_infinite");

		if (rev.data.fd == listenfd) {
			dlog(LOG_DEBUG, "New connection\n");
			if (rev.events & EPOLLIN) {
				handle_new_connection();
			}	
		} else {
			handle_client(rev.events, rev.data.ptr);
		}
	}
	return 0;
}
