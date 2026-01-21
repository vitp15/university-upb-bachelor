## 1 2 3

# RL Homework 1

### 1 Switching process
> I have a dictionary to keep ports for mac addreses, when i get a packet i save source mac with it's port in this dictionary.
> Then i check if i have dest mac in my dictionary i send packet to that port, else i send packet to all other ports excepting port where packet came.
> Also dest port is brodcast i send it to all ports.
>  

### 2 VLAN
> I have a function configure_swich that get all configuration from file and return swich priority and also a dictionary with port types.
> For example: {r-0: 1, r-1: 2, rr-0-1: T, rr-0-2: T} where key is interface_name and value is 'T' for trunk ports or vlan_id for access ports. 
> Another function for this task is add_802_1_header that makes same as it's name says.
> For this task when i get a packet from a port that is not trunk i add this header to packet and send it to next switch, if next destination
> is on a port that is not trunk (but is with same vlan_id) i remove 802.1 header and send the packet. I send packets only to trunk ports or to ports with 
> same vlan_id (for broadcast too).
>  

### STP
> 3\. For this task i have a function initial_bpdu_packet that return a bpdu packet that will be send from root bridge. 
> If i am root bridge i send packets like this every second. When i recive a stp packet i go to function process_bpdu where I make 
> all things same like they are related in homework pseudocode for this task. Also i have a set where i remember blocking ports, 
> and every time when i want to send a packet first i check if port aren't in that set of blocking ports, in this way I prevent my swicthes 
> from infinite loops of packets between them. For remembering details like root_bridge_id, cost_to_root and own_bridge_id i have a class named BpduDetails.
>  
