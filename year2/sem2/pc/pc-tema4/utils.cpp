#include "utils.h"

int openConnection() {
    struct sockaddr_in serv_addr;
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    ERR(sockfd < 0, true, "ERROR opening socket");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_aton(IP, &serv_addr.sin_addr);

    /* connect the socket */
    ERR(connect(sockfd, (struct sockaddr*) &serv_addr, sizeof(serv_addr)) < 0,
                                                true, "Error while connecting");
    return sockfd;
}

void closeConnection(int sockfd) {
    close(sockfd);
}

void reopenConnection(int &sockfd) {
    closeConnection(sockfd);
    sockfd = openConnection();
}

void sendToServer(int sockfd, char *message, int total) {
    int bytes, sent = 0;
    while (sent < total) {
        bytes = write(sockfd, message + sent, total - sent);
        ERR(bytes < 0, true, "Error when writing message to socket");
        if (bytes == 0) {
            break;
        }
        sent += bytes;
    }
}

string receiveFromServer(int sockfd) {
    char response[BUFF_MAX + 1];
    size_t bytes, found_header = string::npos, content_length = string::npos;
    string header_end = "", message = "";
    for (int i = 0; i < 2; i++) {
        header_end += TERMINATOR;
    }
    while (1) {
        bytes = read(sockfd, response, BUFF_MAX);
        ERR(bytes < 0, true, "Error when reading from socket");
        if (bytes == 0) {
            break;
        }
        response[bytes] = 0;
        message += response;
        if (found_header == string::npos) {
            found_header = message.find(header_end);
        }
        if (found_header != string::npos) {
            // If we have header search content length
            if (content_length == string::npos) {
                content_length = message.find("Content-Length: ");
            }
            if (content_length != string::npos) {
                if (content_length + 16 < message.size()) {
                    // Read content length
                    sscanf(message.c_str() + content_length + 16, "%ld", &content_length);
                    break;
                } else {
                    content_length = string::npos;
                }
            } else {
                break;
            }
        }
    }
    // Read content length
    size_t total = content_length + (size_t) found_header + 4;
    while (message.size() < total) {
        bytes = read(sockfd, response,
                total - message.size() < BUFF_MAX ? total - message.size() : BUFF_MAX);
        ERR(bytes < 0, true, "Error when reading from socket");
        if (bytes == 0) {
            break;
        }
        response[bytes] = 0;
        message += response;
    }
    return message;
}

string computeGetRequest(string url, string token, string cookies) {
    string request = "";
    computeType(request, "GET", url);
    computeCommonData(request, token, cookies);
    request += TERMINATOR;
    return request;
}

string computePostRequest(string url, string content_type,
						string body_data, string token, string cookies) {
    string request = "";
    computeType(request, "POST", url);
    // Add content type
    request += "Content-Type: " + content_type + TERMINATOR;
    // Add content length
    request += "Content-Length: " + to_string(body_data.size()) + TERMINATOR;
    computeCommonData(request, token, cookies);
    request += TERMINATOR;
    // Add body data
    request += body_data;
    return request;
}

string computeDeleteRequest(string url, string token, string cookies) {
    string request = "";
    computeType(request, "DELETE", url);
    computeCommonData(request, token, cookies);
    request += TERMINATOR;
    return request;
}

void computeType(string &message, string type, string url) {
    message += type + " " + url + " HTTP/1.1" + TERMINATOR;
}

void computeCommonData(string &message, string token, string cookies) {
    // Add host
    message += "Host: ";
    message += IP;
    message += ":" + to_string(PORT) + TERMINATOR;
    // Add connection keep-alive
    message += "Connection: keep-alive";
    message += TERMINATOR;
    if (token != "") {
        // Add authorization
        message += "Authorization: Bearer " + token + TERMINATOR;
    }
    if (cookies != "") {
        // Add cookies
        message += "Cookie: " + cookies + TERMINATOR;
    }
}

int getResponseStatus(string &response) {
    int response_status = 404;
    int first_space = response.find(" ");
    if (first_space != string::npos) {
        sscanf(response.c_str() + first_space + 1, "%d", &response_status);
    }
    return response_status;
}

string getResponseCookies(string &response) {
    string cookies = "";
    int cookies_start = response.find("Cookie: ");
    if (cookies_start != string::npos) {
        cookies_start += 8;
        int cookies_end = response.find("\r\n", cookies_start);
        if (cookies_end != string::npos) {
            cookies = response.substr(cookies_start, cookies_end - cookies_start);
        }
    }
    return cookies;
}

string getResponseData(string &response) {
    string data = "";
    int data_start = response.find("\r\n\r\n");
    if (data_start != string::npos) {
        data_start += 4;
        data = response.substr(data_start);
    }
    return data;
}

bool hasJson(string &response) {
    int json_start = response.find("application/json");
    if (json_start != string::npos) {
        int content_type = response.find("Content-Type: ");
        if (content_type != string::npos) {
            // check if \r\n is not between Content-type and json
            int exist_newline = response.find("\r\n", content_type);
            if (exist_newline != string::npos && json_start < exist_newline) {
                return true;
            }
        }
    }
    return false;
}
