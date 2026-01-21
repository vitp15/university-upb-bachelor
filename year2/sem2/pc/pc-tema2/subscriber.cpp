#include "utils.h"

void printData(TopicData &topicData);

int main(int argc, char *argv[]) {
    setvbuf(stdout, NULL, _IONBF, BUFSIZ);
    ERR(argc != 4, true, "Usage: ./subscriber id <IP> <PORT>");

	// Create tcp socket
    uint16_t port = atoi(argv[3]);
    int sockfd = socket(AF_INET, SOCK_STREAM, 0), flag = 1;
	ERR(sockfd < 0, true, "Error when trying to create socket");
    ERR(setsockopt(sockfd, IPPROTO_TCP, TCP_NODELAY, (char *)&flag, sizeof(int)),
		false, "Error when trying to disable Nagle alghoritm");
    struct sockaddr_in serv_addr;

    memset(&serv_addr, 0, sizeof(struct sockaddr_in));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    ERR(inet_pton(AF_INET, argv[2], &serv_addr.sin_addr.s_addr) < 0, true, "Invalid IP adress");

    // Connect to server
    ERR(connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0,
		true, "Connection to server failed");
    void *id_data = calloc(MAX_ID_SIZE, sizeof(char));
    memcpy(id_data, argv[1], strlen(argv[1]));
    ERR(sendAll(sockfd, id_data, MAX_ID_SIZE) < 0,
		true, "Error when trying to send data");
    free(id_data);
 
    struct pollfd poll_fds[2];
    int fd_count = 2;

	// Add fileDescriptors to poll
    // At index 0 we will have stdin
    // At index 1 we will have tcp connection to server
    poll_fds[0].fd = STDIN_FILENO;
    poll_fds[0].events = POLLIN;
    poll_fds[1].fd = sockfd;
    poll_fds[1].events = POLLIN;

    char stdin_data[12 + MAX_TOPIC_SIZE];
    char buff[MAX_UDP_SIZE + 2];

    while (1) {
        ERR(poll(poll_fds, fd_count, -1) < 0, true, "Something went wrong on poll");
        if (poll_fds[0].revents & POLLIN) {
			// Data from stdin
            memset(stdin_data, 0, 12 + MAX_TOPIC_SIZE);
            fgets(stdin_data, sizeof(stdin_data), stdin);
            if (!strncmp(stdin_data, "exit", 4) || !strncmp(stdin_data, "subscribe ", 10) ||
                !strncmp(stdin_data, "unsubscribe ", 12)) {
                if (stdin_data[strlen(stdin_data) - 1] == 10) {
                    stdin_data[strlen(stdin_data) - 1] = 0;
                }
                send(sockfd, stdin_data, 12 + MAX_TOPIC_SIZE, 0);
                if (!strncmp(stdin_data, "subscribe ", 10)) {
                    printf("Subscribed to topic %s\n", stdin_data + 10);
                } else if (!strncmp(stdin_data, "unsubscribe ", 12)) {
                    printf("Unsubscribed from topic %s\n", stdin_data + 12);
                }
            } else {
				ERR(true, false, "Only accepted comands are: exit, subscribe <topic>, unsubscribe <topic>");
			}
        } else if (poll_fds[1].revents & POLLIN) {
			// Data from server
            TopicData topicData;
			int rc = recvAll(sockfd, &topicData.size, 2);
            ERR(rc < 0, true, "Error when trying to recive data from server");
            if (rc == 2) {
                topicData.size = ntohs(topicData.size);
                ERR(recvAll(sockfd, ((char*) &topicData) + 2, topicData.size) < 0,
					true, "Error when trying to recive data from server");
                printData(topicData);
            } else {
                break;
            }
        }
    }
    close(sockfd);
    return 0;
}

void printData(TopicData &topicData) {
    printf("%s:%u - %s - ", inet_ntoa({topicData.ip_addr}), topicData.port, topicData.udpData.topic);
    if (topicData.udpData.type == INT) {
        uint32_t val = ntohl(*((int*) (topicData.udpData.data + 1)));
        printf("INT - ");
        if (*topicData.udpData.data && val) {
            printf("-");
        }
        printf("%u\n", val);
    } else if (topicData.udpData.type == SHORT_REAL) {
        uint16_t val = ntohs(*((uint16_t*) topicData.udpData.data));
        printf("SHORT_REAL - %u.%.2u\n", val / 100, val % 100);
    } else if (topicData.udpData.type == FLOAT) {
        uint32_t val = ntohl(*((int*) (topicData.udpData.data + 1)));
        uint8_t zecimals = *(topicData.udpData.data + 5);
        printf("FLOAT - ");
        if (*topicData.udpData.data && val) {
            printf("-");
        }
        char format[11];
        sprintf(format, "%%u.%%.%uu\n", zecimals);
        printf(format , val / (int) pow(10, zecimals), val % (int) pow(10, zecimals));
    } else if (topicData.udpData.type == STRING) {
        printf("STRING - %s\n", topicData.udpData.data);
    }
}
 