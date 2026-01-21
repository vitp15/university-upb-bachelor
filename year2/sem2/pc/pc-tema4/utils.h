#pragma once

#include <bits/stdc++.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include "json.hpp"

#define ERR(assertion, will_exit, err_description)		\
	do {												\
		if (assertion) {								\
			fprintf(stderr, "%s\n", err_description);	\
			if (will_exit) {							\
				exit(errno);							\
			}											\
		}												\
	} while (0)

#define IP "34.246.184.49"
#define PORT 8080
#define BUFF_MAX 4096
#define TERMINATOR "\r\n"

using namespace std;
using json = nlohmann::json;

int openConnection();
void closeConnection(int sockfd);
void reopenConnection(int &sockfd);
void sendToServer(int sockfd, char *message, int total);
string receiveFromServer(int sockfd);
string computeGetRequest(string url, string token, string cookies);
string computePostRequest(string url, string content_type,
						string body_data, string token, string cookies);
string computeDeleteRequest(string url, string token, string cookies);
void computeType(string &message, string type, string url);
void computeCommonData(string &message, string token, string cookies);
int getResponseStatus(string &response);
string getResponseCookies(string &response);
string getResponseData(string &response);
bool hasJson(string &response) ;
