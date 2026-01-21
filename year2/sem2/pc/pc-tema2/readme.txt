Tema 2 PC:

Server:
	To solve this homework, I use an undordered_map to store all data about tcp clients,
I use client id as a key, and value a struct TCPClient with all necesary data. Also i have a vector
with ids, where on each i pos I have client id connected with socket from pos i from poll_fds.
In TCPClient I have a vector with Subscribe struct (all topics on that client are subscribed).
Subscribe struct has a vector of strings with topic separed on nivels (ex: a/+/c/de in my case 
I will store as {"a", "+", "c", "de"})
	First I open a tcp and udp socket, bind them and use listen with tcp, in a pollfd struct I add
on index 0 STDIN, on index 1 TCP socket, and on index 2 UDP socket, memory for this struct are
allocated dinamicly if we need more memory (more clients that our current maximum) realloc it.
	Then in a while loop i handle all cases:
	- If i recive data from stdin check if it is "exit" command,
	if yes close all client sockets (tcp and udp also) and stop the server.
	- If it is a tcp connection accept it and add new socket to poll_fds
	- If it is a message from udp, get it and send to all clients that are subscribed to message topic
	- Else if it is a message from a tcp client check if it is "exit" or "subscribe <topic>" or 
	"unsubscribe <topic>" (else show in a message that we accept only this commands)
	if it was exit command close socket of this client, if subscribe add topic to tcpClient subscribes
	if unsubscribe remove topic from tcpClient subscribes

Subscriber:
	First open tcp socket and connect to the server. In poll_fds array add on index 0 stdin, and on
index 1 socket used to comunicate with server. In a while loop execute poll an handle all cases:
	- If message from stdin, check if it is "exit" or "subscribe <topic>" or "unsubscribe <topic>"
	send it to server, they will handle this cases, else show a message that we accept only this commands
	- If it is a message from server, get message (using protocol described bellow), and show message
	on stdout corresponding with requirments

Protocol that i use other TCP:
	If i send commands exit, subscribe or unsubscribe from client i send fixed maximum numbers that can be
with my sendAll funcion (that use send until they send all bytes) and on server recive data with reciveAll
that works similary with sendAll. Also when i send clientId to server (after creating socket) I make the same
(send maximum id size that is 10 and in server recive all 10 bytes after accepting connection).
	If I want to send data from server to client (message with topic for that client are subscribed) I use
a structure TopicData where i have size (length in bytes for rest of message from struct that will be sended),
udp_client_ip, udp_client_port and also UDPData struct, where i have on 51 bytes topic (with 0 at the final for
topics with length 50), uint8_t type, and 1501 bytes of data (with 0 at the final for data with length 1501).
But i dont send all data, for each type only needed size, if type is 3 send only strlen(data) + rest data 
from struct, in client first i recive only 2 bytes (that are size from TopicData) then from this 2 bytes I
know how much data to recive next, recive and handle it.

Also in my implementation I use ERR macro created by me, first argument are a bool value if they are true
error message will be shown, second argument are bool value that indicates if program will exit, and third 
argument are error message (that will be shown on stderr)
