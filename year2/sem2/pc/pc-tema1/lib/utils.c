#include "utils.h"

uint8_t is_to_me(uint8_t* my_mac, uint8_t* mac) {
	uint8_t broadcast = 1;
	for (uint8_t i = 0; i < 6; i++) {
		if (mac[i] != 0xff) {
			broadcast = 0;
			break;
		}
	}
	if (broadcast) {
		return 2;
	}
	for (uint8_t i = 0; i < 6; i++) {
		if (mac[i] != my_mac[i]) {
			return 0;
		}
	}
	return 1;
}

void print_mac(uint8_t* mac) {
	for (uint8_t i = 0; i < 5; i++) {
		printf("%02x:", mac[i]);
	}
	printf("%02x", mac[5]);
}

void print_ip(uint32_t ip) {
	unsigned char bytes[4];
    bytes[0] = ip & 0xFF;
    bytes[1] = (ip >> 8) & 0xFF;
    bytes[2] = (ip >> 16) & 0xFF;
    bytes[3] = (ip >> 24) & 0xFF;   
    printf("%d.%d.%d.%d", bytes[3], bytes[2], bytes[1], bytes[0]);  
}

ARP_Entry get_mac_entry(ARP_Entry arp_table, uint32_t arp_table_len, uint32_t given_ip) {
	for (int i = 0; i < arp_table_len; i++) {
		if (given_ip == arp_table[i].ip) {
			return &arp_table[i];
		}
	}
	return NULL;
}

uint32_t string_to_ip(char *ip_chr) {
	// return uint32_t ip in network worder
	uint32_t ip = 0;
	char *first_part = malloc(strlen(ip_chr));
	char *start = first_part;
	strcpy(first_part, ip_chr);
	char *second_part = NULL;
	for (int i = 0; i < 3; i++) {
		second_part = strchr(first_part, '.');
		*second_part = 0;
		((char*) &ip)[i] = atoi(first_part);
		first_part = second_part + 1;
	}
	((char*) &ip)[3] = atoi(first_part);
	free(start);
	return ip;
}
