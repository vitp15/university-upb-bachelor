#### Vadim Plămădeală 333CBa
#### locally all tests passed
# Homework 2

> For this homework i implemented a BitTorent model with a tracker and clients as explained bellow
> 

### Tracker
> Tracker will have swarm for all files (that include file hashes seeds and peers for files)
> First of all tracker will wait file details from all clients, after this step it will have all file
> hashes and seeds for them. After this tracker will send a broadcast message to all clients to start
> downloading wanted files.  
> Then tracker will wait messages from any source and it can recive 3 types of messages:  
> 1st is a get request for swarm, for this case tracker will send swarm for a required file back to source
> also tracker will add source to peers of this file  
> 2st is a announce that a client has finished downloading file and tracker will move it from peers to seeds  
> 3rd is a announce that a client has getted all files that he want, traker will add this client in a finished list
> and also will check if all clients has finish notify all clients to finish waitng (in upload thread and in check_aglomeration function)
> 

### Client
> First of all client will read it's input file and send details about files that he has to the tracker, then it will wait
> a signal from tracker to start downloading waiting files. Then a client will has 2 threads (+1 main thread), in one thread
> it will download all wanted files, in second it will response to other clients and upload segments to them, and in third (main thread)
> it will response to other clients that want to know how agglomerate our client was
>

#### Download thread:
> In this thread Client will try to download all wanted files from other clients in this way:
> 1. get swarm from tracker for wanted file (also repeat this after each 10 segments downloaded to be up to date with swarm)
> 2. for each posible peer or seed ask them how aglomerate it was, if response will be -1 peer or seed don't have this file segment
> if response will be 0 peer or seed has file segment and aren't aglomerate at the moment, in this case send an upload_request to them to get the segment
> , if response is >= 1 this peer or seed has 1 or more waiting clients to download from it, if we dont found a 0 response, get file from less
> aglomerated seed or peer (send to it a force_get message for them to add us in waiting list for download).
> 3. wait response for our segment hash if it wasn't "NACK" we recived file segment, and mark it as recived
> 
> When all segments from a file was getted announe tracker that we finished to recive this file and also write it hashes in output file for homework
>

#### Upload thread:
> In this thread Client will wait upload requests from other clients, when we recive a request 
> (if filename is "" this is a message that all clients finished and we can finish waiting) , we search
> filename segment and check hashes if they are the same send "ACK" else "NACK", also delete source from
> waiting_clients because he getted segment from us
>

#### Check Agglomeration thread (also main thread for peer):
> In this thread Client will wait request about how aglomerate it was, each client has it's own waiting list
> where they has all wainting clients that want do download a segment from it. When we recive a request check if we have that segment
> if no return -1 else return waiting_clients.size() (if size was 0 add directly source in this list).
> If request was to force download from this client add source to waiting list.
> If file name was "" this is a message from tracker that all clients finished and we can finish waiting
> 
