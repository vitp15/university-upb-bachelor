#include "utils.h"

void registerUser(int sockfd);
void login(int sockfd, string &cookies);
void enterLibrary(int sockfd, string &cookies, string &token);
void getBooks(int sockfd, string &cookies, string &token);
void getBook(int sockfd, string &cookies, string &token);
void addBook(int sockfd, string &cookies, string &token);
void deleteBook(int sockfd, string &cookies, string &token);
void logout(int sockfd, string &cookies, string &token);

int main() {
    int sockfd = openConnection();
    string command = "", cookies = "", token = "";
    while (command != "exit") {
        cin >> command;
        if (command == "register") {
            registerUser(sockfd);
        } else if (command == "login") {
            login(sockfd, cookies);
        } else if (command == "enter_library") {
            enterLibrary(sockfd, cookies, token);
        } else if (command == "get_books") {
            getBooks(sockfd, cookies, token);
        } else if (command == "get_book") {
            getBook(sockfd, cookies, token); 
        } else if (command == "add_book") {
            addBook(sockfd, cookies, token);
        } else if (command == "delete_book") {
            deleteBook(sockfd, cookies, token);
        } else if (command == "logout") {
            logout(sockfd, cookies, token);
        } else if (command == "exit") {
            cout << "SUCCES: Close program\n";
        } else {
            cout << "ERROR: Command " << command << " is not accepted\n";
            continue;
        }
        reopenConnection(sockfd);
    }
    closeConnection(sockfd);
    return 0;
}

void registerUser(int sockfd) {
    string username, password;
    json data;
    cout << "username=";
    cin >> username;
    cout << "password=";
    cin >> password;
    data["username"] = username;
    data["password"] = password;
    string request = computePostRequest("/api/v1/tema/auth/register",
                            "application/json", data.dump(), "", "");
    sendToServer(sockfd, (char*) request.c_str(), request.size());
    string response = receiveFromServer(sockfd);
    if (getResponseStatus(response) / 100 == 2) {
        cout << "SUCCESS: User registered successfully!\n";
    } else if (hasJson(response)) {
        json data = json::parse(getResponseData(response));
        cout << "ERROR: " << data["error"] << "\n";
    } else {
        cout << "ERROR: " << getResponseData(response) << "\n";
    }
}

void login(int sockfd, string &cookies) {
    string username, password;
    json data;
    cout << "username=";
    cin >> username;
    cout << "password=";
    cin >> password;
    data["username"] = username;
    data["password"] = password;
    string request = computePostRequest("/api/v1/tema/auth/login",
                            "application/json", data.dump(), "", "");
    sendToServer(sockfd, (char*) request.c_str(), request.size());
    string response = receiveFromServer(sockfd);
    if (getResponseStatus(response) / 100 == 2) {
        cookies = getResponseCookies(response);
        cout << "SUCCESS: The user has been successfully logged in\n";
    } else if (hasJson(response)) {
        json data = json::parse(getResponseData(response));
        cout << "ERROR: " << data["error"] << "\n";
    } else {
        cout << "ERROR: " << getResponseData(response) << "\n";
    }
}

void enterLibrary(int sockfd, string &cookies, string &token) {
    string request = computeGetRequest("/api/v1/tema/library/access", "", cookies);
    sendToServer(sockfd, (char*) request.c_str(), request.size());
    string response = receiveFromServer(sockfd);
    if (getResponseStatus(response) / 100 == 2) {
        json data = json::parse(getResponseData(response));
        token = data["token"];
        cout << "SUCCESS: The user has access to the library\n";
    } else if (hasJson(response)) {
        json data = json::parse(getResponseData(response));
        cout << "ERROR: " << data["error"] << "\n";
    } else {
        cout << "ERROR: " << getResponseData(response) << "\n";
    }
}

void getBooks(int sockfd, string &cookies, string &token) {
    string request = computeGetRequest("/api/v1/tema/library/books", token, cookies);
    sendToServer(sockfd, (char*) request.c_str(), request.size());
    string response = receiveFromServer(sockfd);
    if (getResponseStatus(response) / 100 == 2) {
        cout << "SUCCESS:\n"
            << json::parse(getResponseData(response)).dump(4) << "\n";
    } else if (hasJson(response)) {
        json data = json::parse(getResponseData(response));
        cout << "ERROR: " << data["error"] << "\n";
    } else {
        cout << "ERROR: " << getResponseData(response) << "\n";
    }
}

void getBook(int sockfd, string &cookies, string &token) {
    string id;
    cout << "id=";
    cin >> id;
    string request = computeGetRequest("/api/v1/tema/library/books/" + id, token, cookies);
    sendToServer(sockfd, (char*) request.c_str(), request.size());
    string response = receiveFromServer(sockfd);
    if (getResponseStatus(response) / 100 == 2) {
        cout << "SUCCESS:\n"  << json::parse(getResponseData(response)).dump(4) << "\n";
    } else if (hasJson(response)) {
        json data = json::parse(getResponseData(response));
        cout << "ERROR: " << data["error"] << "\n";
    } else {
        cout << "ERROR: " << getResponseData(response) << "\n";
    }
}

void addBook(int sockfd, string &cookies, string &token) {
    string title, author, genre, publisher, page_count_str;
    int page_count = 0;
    cout << "title=";
    cin.ignore();
    getline(cin, title);
    cout << "author=";
    getline(cin, author);
    cout << "genre=";
    getline(cin, genre);
    cout << "publisher=";
    getline(cin, publisher);
    cout << "page_count=";
    getline(cin, page_count_str);
    for (char ch : page_count_str) {
        if (!isdigit(ch)) {
            cout << "ERROR: Incorrect data type for number of pages\n";
            return;
        }
    }
    page_count = stoi(page_count_str);
    json data;
    data["title"] = title;
    data["author"] = author;
    data["genre"] = genre;
    data["page_count"] = page_count;
    data["publisher"] = publisher;
    string request = computePostRequest("/api/v1/tema/library/books",
                    "application/json", data.dump(), token, cookies);
    sendToServer(sockfd, (char*) request.c_str(), request.size());
    string response = receiveFromServer(sockfd);
    if (getResponseStatus(response) / 100 == 2) {
        cout << "SUCCESS: The book has been successfully added\n";
    } else if (hasJson(response)) {
        json data = json::parse(getResponseData(response));
        cout << "ERROR: " << data["error"] << "\n";
    } else {
        cout << "ERROR: " << getResponseData(response) << "\n";
    }
}

void deleteBook(int sockfd, string &cookies, string &token) {
    string id;
    cout << "id=";
    cin >> id;
    string request = computeDeleteRequest("/api/v1/tema/library/books/" + id, token, cookies);
    sendToServer(sockfd, (char*) request.c_str(), request.size());
    string response = receiveFromServer(sockfd);
    if (getResponseStatus(response) / 100 == 2) {
        cout << "SUCCESS: The book with id " << id << " has been successfully deleted!\n";
    } else if (hasJson(response)) {
        json data = json::parse(getResponseData(response));
        cout << "ERROR: " << data["error"] << "\n";
    } else {
        cout << "ERROR: " << getResponseData(response) << "\n";
    }
}

void logout(int sockfd, string &cookies, string &token) {
    string request = computeGetRequest("/api/v1/tema/auth/logout", token, cookies);
    sendToServer(sockfd, (char*) request.c_str(), request.size());
    string response = receiveFromServer(sockfd);
    if (getResponseStatus(response) / 100 == 2) {
        cookies = "";
        token = "";
        cout << "SUCCESS: The user has successfully logged out!\n";
    } else if (hasJson(response)) {
        json data = json::parse(getResponseData(response));
        cout << "ERROR: " << data["error"] << "\n";
    } else {
        cout << "ERROR: " << getResponseData(response) << "\n";
    }
}
