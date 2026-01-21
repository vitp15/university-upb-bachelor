#include "utils.h"

// Recive len bytes from sockfd in buffer
int recvAll(int sockfd, void *buffer, size_t len) {
    size_t bytes_received = 0;
    while (bytes_received < len) {
        int received = recv(sockfd, (char*) buffer + bytes_received, len - bytes_received, 0);
        if (received <= 0)
            return bytes_received;
        bytes_received += received;
    }
    return bytes_received;
}

// Send len bytes from buffer to sockfd
int sendAll(int sockfd, void *buffer, size_t len) {
    size_t bytes_sent = 0;
    while(bytes_sent < len) {
        int sent = send(sockfd, (char*) buffer + bytes_sent, len - bytes_sent, 0);
        if (sent < 0)
            return bytes_sent;
        bytes_sent += sent;
    }
    return bytes_sent;
}

// Check if if exist in ids
bool existID(vector<string> ids, string id, int num_sockets) {
	for (int i = 3; i < num_sockets; i++) {
		if (id == ids[i]) {
			return true;
		}
	}
	return false;
}

// Return true if topic to unsubscribe exist and you unsubscribe from it, else false
bool removeSubscribe(vector<Subscribe> &subscribes, Subscribe subscribe) {
    bool exist = false;
    for (int i = 0; i < subscribes.size(); i++) {
        if (isEqualSubscribe(subscribes[i], subscribe)) {
            subscribes.erase(subscribes.begin() + i);
            i--;
            exist = true;
        }
    }
    return exist;
}

// Check if two subscribes are equal
bool isEqualSubscribe(Subscribe &a, Subscribe &b) {
    if (a.topics.size() != b.topics.size()) {
        return false;
    }
    for (int i = 0; i < a.topics.size(); i++) {
        if (a.topics[i] != b.topics[i]) {
            return false;
        }
    }
    return true;
}

// Create a Subscribe struct from char* topics
Subscribe createSubscribe(char *topics) {
    char *topic = topics;
    char *nxt_topic;
    Subscribe subscribe;
    while ((nxt_topic = strchr(topic, '/'))) {
        *nxt_topic = 0;
        string str_topic = topic;
        topic = nxt_topic + 1;
        subscribe.topics.push_back(str_topic);
    }
    string str_topic = topic;
    subscribe.topics.push_back(str_topic);
    return subscribe;
}

// Check if tcpClient has topic (with wilcard also)
bool hasTopic(TCPClient &tcpClient, Subscribe &topic) {
    for (int i = 0; i < tcpClient.subcribes.size(); i++) {
        if (equalWildcardTopic(tcpClient.subcribes[i], topic)) {
            return true;
        }
    }
    return false;
}

// Check if Subscribe t1 equal with t2 (working with wilcards too)
// t1 can be with wildcards, t2 no for correct result
bool equalWildcardTopic(Subscribe &t1, Subscribe &t2) {
    int i = 0, j = 0, last_pos_j = -1, last_pos_i = 0;
    while (i < t1.topics.size() && j < t2.topics.size()) {
        if (t1.topics[i] == "*" && i == t1.topics.size() - 1) {
            return true;
        } else if (t1.topics[i] != t2.topics[j] && t1.topics[i] != "+" &&
                    t1.topics[i] != "*") {
            if (last_pos_j == -1) {
                return false;
            } else {
                j = last_pos_j;
                i = last_pos_i;
                continue;
            }
        } else if (t1.topics[i] == "*") {
            i++;
            while (j < t2.topics.size()) {
                if (t2.topics[j] != t1.topics[i]) {
                    j++;
                } else {
                    break;
                }
            }
            if (j == t2.topics.size()) {
                return false;
            } else {
                last_pos_j = j + 1;
                last_pos_i = i - 1;
            }
        }
        i++;
        j++;
        if (i == t1.topics.size() && j < t2.topics.size() && last_pos_j != -1) {
            j = last_pos_j;
            i = last_pos_i;
        }
    }
    if (i < t1.topics.size() || j < t2.topics.size()) {
        if (i == t1.topics.size() - 1 && t1.topics[i] == "*" && j == t2.topics.size()) {
            return true;
        }
        return false;
    } else {
        return true;
    }
}
