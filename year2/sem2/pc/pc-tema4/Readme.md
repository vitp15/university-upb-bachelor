# Homewrk 4 PC

> For this homewrok I use nlohmann library to work with json (create json from string and back). 
> Also i created a utils.cpp file where i have functions to open and close connection, to send and recive 
> data to/from server. Also I have functions to create messages for POST, GET and DELETE requests. Also 
> functions to extract response status, data , cookies, and to check if response data is of type json.  
> The main file is client.cpp (and executable is client). In main I handle all commands from input and 
> execute it (for each case i have functions).  
> PS: for errors check if is type json if yes extract message from field "error" and print it  
>

## Accepted commands:

### register:
> Read username and password from stdin, compute POST message and send it to server. Get response from server 
> and print a intuitive message if success or fail
>

### login:
> Read username and password from stdin, compute POST message and send it to server. Get response from server 
> and print a intuitive message if success or fail, also save cookie geted in response , we will use it later 
> to confirm current seseion.
>

### enter_library:
> Compute GET request and send it to server. Get response from server and print a intuitive message if success or fail
>

### get_books:
> Compute GET request and send it to server. Get response from server and print a intuitive message if fail 
> and if success deserialize it with used json library and print information about books
>

### get_book:
> Read id from stdin compute GET request and send it to server. Get response from server and print a intuitive message if fail 
> and if success deserialize it with used json library and print information about book
>

### add_book:
> Read all needed details for a new book from stdin , check if this data is valide if yes compute a POST request send 
> it to server, get response back and print a intuitive message if success or fail
>

### delete_book:
> Read id from stdin compute DELETE request and send it to server. Get response from server and print a intuitive message 
> if fail or if success
>

### logout:
> Compute GET message and send it to server, delete cookies and token, get response back from server and print a intuitive message 
> if fail or if success
>

### exit:
> Close program
>
