#include "utils.h"

void createTCPConnection(int tcpfd, int &enable_tcp,
		struct sockaddr_in &serv_addr_tcp, int port, int max_curr_conn);
void createUDPConnection(int udpfd, int &enable_udp,
		struct sockaddr_in &serv_addr_udp, int port);
bool handleSTDIN(struct pollfd *poll_fds, int &num_sockets);
void handleTCPConnection(int tcpfd, unordered_map<string, TCPClient> &tcpClients,
		vector<string> &ids, struct pollfd **poll_fds, int &num_sockets, int &max_curr_conn);
void closeClient(vector<string> &ids, int i, struct pollfd *poll_fds, int &num_sockets);
void handleUDP(int fd, char *buff, int num_sockets, struct pollfd *poll_fds,
                unordered_map<string, TCPClient> &tcpClients, vector<string> &ids);

int main(int argc, char *argv[]) {
    setvbuf(stdout, NULL, _IONBF, BUFSIZ);
	ERR(argc != 2, true, "Usage: ./server <PORT>");

	// create tcp socket
    uint16_t port = atoi(argv[1]);
	int flag = 1, enable_tcp = 1, enable_udp = 1;
    int tcpfd = socket(AF_INET, SOCK_STREAM, 0);
	ERR(tcpfd == -1, true, "Error when trying to create tcp socket");
	ERR(setsockopt(tcpfd, IPPROTO_TCP, TCP_NODELAY, (char *)&flag, sizeof(int)) == -1, true,
		"Something went worng when disable Nagle alghoritm for tcp socket");

	// cerate udp socket
    int udpfd = socket(AF_INET, SOCK_DGRAM, 0);
	ERR(udpfd == -1, true, "Error when trying to create udp socket");

	int max_curr_conn = MAX_START_CONNECTIONS, num_sockets = 3;
	// if we will need more connections we will realloc
    struct pollfd *poll_fds = (struct pollfd*) calloc(max_curr_conn, sizeof(struct pollfd));
	vector<string> ids(max_curr_conn);
	unordered_map<string, TCPClient> tcpClients;
    bool work = true;
    char buff[MAX_UDP_SIZE];

	struct sockaddr_in serv_addr_tcp, serv_addr_udp;
    createTCPConnection(tcpfd, enable_tcp, serv_addr_tcp, port, max_curr_conn);
    createUDPConnection(udpfd, enable_udp, serv_addr_udp, port);

    // Add fileDescriptors to poll
    // At index 0 we will have stdin
    // At index 1 we will have udp connection
    // At index 2 we will have udp connection
    poll_fds[0].fd = STDIN_FILENO;
    poll_fds[0].events = POLLIN;
    poll_fds[1].fd = tcpfd;
    poll_fds[1].events = POLLIN;
    poll_fds[2].fd = udpfd;
    poll_fds[2].events = POLLIN;

    while (work) {
		ERR(poll(poll_fds, num_sockets, -1) < 0, true, "Something went wrong on poll");
        int last_num_sockets = num_sockets;
        for (int i = 0; i < last_num_sockets; i++) {
            if (poll_fds[i].revents & POLLIN) {
                if (poll_fds[i].fd == STDIN_FILENO) {
                    if (handleSTDIN(poll_fds, num_sockets)) {
                        work = false;
                        break;
                    }
                } else if (poll_fds[i].fd == tcpfd) {
                    handleTCPConnection(tcpfd, tcpClients, ids, &poll_fds,
												num_sockets, max_curr_conn);
                } else if (poll_fds[i].fd == udpfd) {
                    handleUDP(udpfd, buff, num_sockets, poll_fds, tcpClients, ids);
                } else {
					// Data from tcp client
                    char buff[MAX_TOPIC_SIZE + 12];
                    int rc = recvAll(poll_fds[i].fd, buff, sizeof(buff));
					ERR(rc < 0, true, "Error when trying to recive informations");
                    if (rc == 0 || !strcmp(buff, "exit")) {
                        closeClient(ids, i, poll_fds, num_sockets);
                    } else if (!strncmp(buff, "subscribe ", 10)) {
                        Subscribe subscribe = createSubscribe(buff + 10);
                        tcpClients[ids[i]].subcribes.push_back(subscribe);
                    } else if (!strncmp(buff, "unsubscribe ", 12)) {
                        Subscribe subscribe = createSubscribe(buff + 12);
                        removeSubscribe(tcpClients[ids[i]].subcribes, subscribe);
                    } else {
						ERR(true, false,
							"We recived a wrong command, accepted commands are: exit, subscribe, unsubscribe");
					}
                }
            }
        }
    }
	free(poll_fds);
    return 0;
}

void createTCPConnection(int tcpfd, int &enable_tcp,
		struct sockaddr_in &serv_addr_tcp, int port, int max_curr_conn) {
    // Make ports reusable, in case we run this really fast two times in a row
    ERR(setsockopt(tcpfd, SOL_SOCKET, SO_REUSEADDR, &enable_tcp, sizeof(int)) < 0,
		false, "Error when trying to make socket reusable");

    memset(&serv_addr_tcp, 0, sizeof(struct sockaddr_in));
    serv_addr_tcp.sin_family = AF_INET;
    serv_addr_tcp.sin_port = htons(port);
    ERR(inet_pton(AF_INET, IP, &serv_addr_tcp.sin_addr.s_addr) < 0,
		true, "Wrong ip adress");

    // Bind the socket with the server address.
    ERR(bind(tcpfd, (const struct sockaddr *)&serv_addr_tcp, sizeof(serv_addr_tcp)) < 0,
		true, "Filed to bind tcp socket");
    // Set tcp socket for listen
    ERR(listen(tcpfd, max_curr_conn) < 0,
		true, "Failed to listen tcp socket");
}

void createUDPConnection(int udpfd, int &enable_udp,
		struct sockaddr_in &serv_addr_udp, int port) {
    // Make ports reusable, in case we run this really fast two times in a row
    ERR(setsockopt(udpfd, SOL_SOCKET, SO_REUSEADDR, &enable_udp, sizeof(int)) < 0,
		false, "Error when trying to make socket reusable");

    memset(&serv_addr_udp, 0, sizeof(serv_addr_udp));
    serv_addr_udp.sin_family = AF_INET;
    // /* 0.0.0.0, basically match any IP */
    serv_addr_udp.sin_addr.s_addr = INADDR_ANY;
    serv_addr_udp.sin_port = htons(port);

    // Bind the socket with the server address
    ERR(bind(udpfd, (const struct sockaddr *)&serv_addr_udp, sizeof(serv_addr_udp)) < 0,
		true, "Filed to bind udp socket");
}

void handleTCPConnection(int tcpfd, unordered_map<string, TCPClient> &tcpClients,
		vector<string> &ids, struct pollfd **poll_fds, int &num_sockets, int &max_curr_conn) {
    struct sockaddr_in cli_addr;
    socklen_t cli_len = sizeof(cli_addr);
	int flag = 1;
    int newsockfd = accept(tcpfd, (struct sockaddr *)&cli_addr, &cli_len);
	ERR(newsockfd < 0, true, "Error when trying to accept new tcp connection");
	ERR(setsockopt(newsockfd, IPPROTO_TCP, TCP_NODELAY, (char *)&flag, sizeof(int)) < 0,
		false, "Something went wrong when try to disable Nagle alghoritm for new connection");
    char buff[MAX_ID_SIZE] = {0};
    ERR(recvAll(newsockfd, buff, MAX_ID_SIZE) < 0,
		true, "Error when trying to recive data");
    string new_id = buff;
    if (!existID(ids, new_id, num_sockets)) {
		(*poll_fds)[num_sockets].fd = newsockfd;
        (*poll_fds)[num_sockets].events = POLLIN;
        ids[num_sockets] = new_id;
		if (tcpClients.find(new_id) == tcpClients.end()) {
			tcpClients[new_id] = {};
		}
        num_sockets++;
		if (num_sockets >= max_curr_conn) {
			// realloc for new connections (new_size  = old_size + old_size / 2)
			void *new_poll_fds = realloc(*poll_fds, max_curr_conn / 2 + max_curr_conn);
			ERR(!new_poll_fds, true, "Cant reallocate memory");
			*poll_fds = (struct pollfd*) new_poll_fds;
			ids.resize(max_curr_conn / 2 + max_curr_conn);
			ERR(listen(tcpfd, max_curr_conn / 2 + max_curr_conn),
				true, "Error when tring to listen with more connections");
			max_curr_conn += (max_curr_conn / 2);
		}
        printf("New client %s connected from %s:%d.\n", buff,
                inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
    } else {
        printf("Client %s already connected.\n", buff);
        close(newsockfd);
    }
}

bool handleSTDIN(struct pollfd *poll_fds, int &num_sockets) {
    char buff[10] = {0};
    fgets(buff, sizeof(buff), stdin);
    if (buff[strlen(buff) - 1] == 10) {
        buff[strlen(buff) - 1] = 0;
    }
    if (!strcmp(buff, "exit")) {
        for (int j = 0; j < num_sockets; j++) {
            close(poll_fds[j].fd);
        }
        return true;
    } else {
        ERR(true, false, "Only accepted input from server is: exit");
        return false;
    }
}

void closeClient(vector<string> &ids, int i, struct pollfd *poll_fds, int &num_sockets) {
    printf("Client %s disconnected.\n", ids[i].c_str());
    close(poll_fds[i].fd);
    num_sockets--;
    for (int j = i; j < num_sockets; j++) {
        poll_fds[j] = poll_fds[j + 1];
        ids[j] = ids[j + 1];
    }
}

void handleUDP(int fd, char *buff, int num_sockets, struct pollfd *poll_fds,
                unordered_map<string, TCPClient> &tcpClients, vector<string> &ids) {
    memset(buff, 0, MAX_UDP_SIZE);
    struct sockaddr_in client_addr;
    socklen_t clen = sizeof(client_addr);
   	ERR(recvfrom(fd, buff , MAX_UDP_SIZE, 0, (struct sockaddr *)&client_addr, &clen) < 0,
		true, "Error when tring to recive data from udp");

    uint16_t size = 0;
    if (buff[50] == INT) {
        size = 5;
    } else if (buff[50] == SHORT_REAL) {
        size = 2;
    } else if (buff[50] == FLOAT) {
        size = 6;
    } else if (buff[50] == STRING) {
        size = MAX_UDP_DATA + 1;
    }

	// Create struct that we will send to clients
    TopicData topicData;
    topicData.ip_addr = client_addr.sin_addr.s_addr;
    topicData.port = client_addr.sin_port;
    memcpy(topicData.udpData.topic, buff, MAX_TOPIC_SIZE);
    topicData.udpData.topic[MAX_TOPIC_SIZE] = 0;
    topicData.udpData.type = buff[50];
    memcpy(topicData.udpData.data, buff + 51, size);
    topicData.udpData.data[MAX_UDP_DATA] = 0;

    size += 58;
    topicData.size = htons(size);
    Subscribe topic = createSubscribe(buff);
    for (int i = 3; i < num_sockets; i++) {
        if (hasTopic(tcpClients[ids[i]], topic)) {
            ERR(sendAll(poll_fds[i].fd, &topicData, size + 2) < 0,
				true, "Something went wrong when trying to send data to clients");
        }
    }
}
