#pragma once

#include <arpa/inet.h>
#include <string.h>
#include "queue.h"
#include "lib.h"
#include "protocols.h"
#include "trie.h"

#define ETHERTYPE_IP 0x0800
#define ETHERTYPE_ARP 0x0806
#define OP_REQUEST 1
#define OP_REPLY 2

typedef struct route_table_entry *RT_Entry, rtentry;
typedef struct arp_table_entry *ARP_Entry, arpentry;
typedef struct arp_header *ARP_hdr, arphdr;
typedef struct ether_header *ETH_hdr, ethhdr;
typedef struct iphdr *IP_hdr, iphdr;
typedef struct icmphdr *ICMP_hdr, icmphdr;

typedef struct data_in_queue {
    char *data;
    uint32_t len;
} *QueueData, queuedata;

/* print mac in human readable format */
void print_mac(uint8_t* mac);

/* print ip in human readble mode (ntohl if from network) */
void print_ip(uint32_t ip);

/* return 1 if my_mac == mac
2 if mac == 0xff:ff:ff:ff:ff:ff
0 else */
uint8_t is_to_me(uint8_t* my_mac, uint8_t* mac);

/* Return MAC address of given_ip */
ARP_Entry get_mac_entry(ARP_Entry arp_table, uint32_t arp_table_len, uint32_t given_ip);

/* Return ip in uint_t32 from a char* format */
uint32_t string_to_ip(char *ip_chr);
