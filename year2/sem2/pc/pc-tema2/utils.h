#pragma once

#include <bits/stdc++.h>
#include <arpa/inet.h>
#include <errno.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <poll.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/timerfd.h>
#include <sys/time.h>
#include <ctype.h>
#include <sys/poll.h>
#include <errno.h>

#define ERR(assertion, will_exit, err_description)		\
	do {												\
		if (assertion) {								\
			fprintf(stderr, "%s\n", err_description);	\
			if (will_exit) {							\
				exit(errno);							\
			}											\
		}												\
	} while (0)

#define MAX_START_CONNECTIONS 32
#define MAX_UDP_SIZE 1551
#define MAX_UDP_DATA 1500
#define MAX_TOPIC_SIZE 50
#define MAX_ID_SIZE 10
#define IP "127.0.0.1"
#define INT 0
#define SHORT_REAL 1
#define FLOAT 2
#define STRING 3

using namespace std;

struct Subscribe {
    vector<string> topics;
};

struct TCPClient {
    vector<Subscribe> subcribes;
};

struct UDPData {
    char topic[MAX_TOPIC_SIZE + 1];
    uint8_t type;
    char data[MAX_UDP_DATA + 1];
} __attribute__ ((packed));

struct TopicData {
    uint16_t size;
    uint32_t ip_addr;
    uint16_t port;
    UDPData udpData;
} __attribute__ ((packed));

int recvAll(int sockfd, void *buffer, size_t len);
int sendAll(int sockfd, void *buffer, size_t len);
bool existID(vector<string> ids, string id, int num_sockets);
Subscribe createSubscribe(char *topics);
bool removeSubscribe(vector<Subscribe> &subscribes, Subscribe subscribe);
bool isEqualSubscribe(Subscribe &a, Subscribe &b);
bool hasTopic(TCPClient &tcpClient, Subscribe &topic);
bool equalWildcardTopic(Subscribe &t1, Subscribe &t2);
