#include "utils.h"

void ipv4(char *buf, size_t len, int interface, ETH_hdr eth_hdr, TrieNode trie,
			ARP_Entry arp_table, uint32_t arp_table_len, queue waiting_pakets);
void arp(char *buf, uint32_t len, int interface, TrieNode trie, ETH_hdr eth_hdr,
		ARP_Entry arp_table, uint32_t *arp_table_len, queue waiting_pakets);
void send_from_queue(queue waiting_pakets, ARP_Entry arp_table, uint32_t arp_table_len, TrieNode trie);
void send_icmp_echo_reply(char *buf, size_t len, int interface, ETH_hdr eth_hdr, IP_hdr ip_hdr, ICMP_hdr icmp_hdr);
void send_icmp_msg_error(char *buf, size_t len, int interface, ETH_hdr eth_hdr, IP_hdr ip_hdr,
											uint16_t old_checksum, uint8_t type, uint8_t code);
void require_mac(RT_Entry bst_route);

int main(int argc, char *argv[])
{
	char buf[MAX_PACKET_LEN];

	// Do not modify this line
	init(argc - 2, argv + 2);

	RT_Entry rtable = malloc(100000 * sizeof(rtentry));
	ARP_Entry arp_table = malloc(100000 * sizeof(arpentry));
	uint32_t rtable_len = read_rtable(argv[1], rtable);
	uint32_t arp_table_len = 0;
	TrieNode trie = create_trie_from_rtable(rtable, rtable_len);
	queue waiting_packets = queue_create();

	while (1) {
		int interface;
		size_t len;

		interface = recv_from_any_link(buf, &len);
		DIE(interface < 0, "recv_from_any_links");

		ETH_hdr eth_hdr = (ETH_hdr) buf;

		uint8_t my_mac[6];
		get_interface_mac(interface, my_mac);

		if (!is_to_me(my_mac, eth_hdr->ether_dhost)) {
			printf("Dropping packet not for me... (Message type: %s)\nMY_MAC: ", 
					htons(ETHERTYPE_IP) == eth_hdr->ether_type ? "IPv4" : 
					htons(ETHERTYPE_ARP) == eth_hdr->ether_type ? "ARP" : "Other not ipv4 or arp");
			print_mac(my_mac);
			printf("\nMessage was to MAC: ");
			print_mac(eth_hdr->ether_dhost);
			printf("\n\n");
			continue;
		}

		if (eth_hdr->ether_type == htons(ETHERTYPE_IP)) {
			ipv4(buf, len, interface, eth_hdr, trie, arp_table, arp_table_len, waiting_packets);
		} else if (eth_hdr->ether_type == htons(ETHERTYPE_ARP)) {
			arp(buf, len, interface, trie, eth_hdr, arp_table, &arp_table_len, waiting_packets);
		} else {
			printf("Something else (ether type)\n");
		}
	}

	// Unuseful because they will run infinitly but let them be...
	free_trie(trie);
	free(rtable);
	free(arp_table);
}

/* Procede ipv4 paket */
void ipv4(char *buf, size_t len, int interface, ETH_hdr eth_hdr, TrieNode trie,
			ARP_Entry arp_table, uint32_t arp_table_len, queue waiting_pakets) {
	IP_hdr ip_hdr = (IP_hdr) (buf + sizeof(ethhdr));

	// Verify checksum
	uint16_t old_checksum = ip_hdr->check;
	ip_hdr->check = 0;
	if (old_checksum != htons(checksum((uint16_t*) ip_hdr, sizeof(iphdr)))) {
		printf("Dropping packet wrong checksum\n");
		return;
	}

	// Check TTL
	if (ip_hdr->ttl > 1) {
		(ip_hdr->ttl)--;
	} else {
		printf("\nDropping packet ttl <= 1\n");
		send_icmp_msg_error(buf, len, interface, eth_hdr, ip_hdr, old_checksum, 11, 0);
		return;
	}

	if (ip_hdr->daddr == string_to_ip(get_interface_ip(interface))) {
		ICMP_hdr icmp_hdr = (ICMP_hdr) (buf + sizeof(ethhdr) + sizeof(iphdr));
		if (icmp_hdr->type != 8 || icmp_hdr->code != 0) {
			printf("We dont respond momentanly to this types\n");
			return;
		}
		send_icmp_echo_reply(buf, len, interface, eth_hdr, ip_hdr, icmp_hdr);
		return;
	}

	// Search best route
	RT_Entry bst_route = best_route(trie, ip_hdr->daddr);
	if (!bst_route) {
		printf("I dont found route for this destination\n");
		send_icmp_msg_error(buf, len, interface, eth_hdr, ip_hdr, old_checksum, 3, 0);
		return;
	}

	// Update checksum
	ip_hdr->check = ~(~old_checksum +  ~((uint16_t) (ip_hdr->ttl + 1)) + (uint16_t) ip_hdr->ttl) - 1;

	// Get next mac
	get_interface_mac(bst_route->interface, eth_hdr->ether_shost);
	ARP_Entry arp_entry = get_mac_entry(arp_table, arp_table_len, bst_route->next_hop);
	if (!arp_entry) {
		QueueData queue_data = malloc(sizeof(queuedata));
		queue_data->data = malloc(len);
		memcpy(queue_data->data, buf, len);
		queue_data->len = len;

		queue_enq(waiting_pakets, queue_data);
		require_mac(bst_route);
		return;
	}
	uint8_t *new_dest = arp_entry->mac;
	memcpy(eth_hdr->ether_dhost, new_dest, sizeof(eth_hdr->ether_dhost));

	send_to_link(bst_route->interface, buf, len);
}

/* Procede arp paket */
void arp(char *buf, uint32_t len, int interface, TrieNode trie, ETH_hdr eth_hdr,
		ARP_Entry arp_table, uint32_t *arp_table_len, queue waiting_pakets) {
	ARP_hdr arp_hdr = (ARP_hdr) (buf + sizeof(ethhdr));
	if (arp_hdr->op == htons(OP_REQUEST)) {
		if (string_to_ip(get_interface_ip(interface)) != arp_hdr->tpa) {
			printf("Not my ip, droping packet\n");
			return;
		}

		// set ether proprietes
		memcpy(eth_hdr->ether_dhost, eth_hdr->ether_shost, 6);
		get_interface_mac(interface, eth_hdr->ether_shost);

		// set arp proprietes
		arp_hdr->op = htons(OP_REPLY);
		memcpy(arp_hdr->tha, eth_hdr->ether_dhost, 6);
		uint32_t my_ip = arp_hdr->tpa;
		arp_hdr->tpa = arp_hdr->spa;
		get_interface_mac(interface, arp_hdr->sha);
		arp_hdr->spa = my_ip;

		send_to_link(interface, buf, len);
		return;
	} else if (arp_hdr->op == htons(OP_REPLY)) {
		// add in arp table
		arp_table[*arp_table_len].ip = arp_hdr->spa;
		memcpy(arp_table[*arp_table_len].mac, arp_hdr->sha, 6);
		(*arp_table_len)++;

		send_from_queue(waiting_pakets, arp_table, *arp_table_len, trie);
	} else {
		printf("Arp op another than request or reply (not our cases)\n");
	}
}

/* Send all pakets from queue for what we know destination mac */
void send_from_queue(queue waiting_pakets, ARP_Entry arp_table, uint32_t arp_table_len, TrieNode trie) {
	queue temporar_q = queue_create();
	while (!queue_empty(waiting_pakets)) {
		QueueData queue_data = queue_deq(waiting_pakets);
		char *data = queue_data->data;
		ETH_hdr eth_hdr = (ETH_hdr) data;
		if (eth_hdr->ether_type == htons(ETHERTYPE_IP)) {
			IP_hdr ip_hdr = (IP_hdr) (data + sizeof(ethhdr));
			RT_Entry bst_route = best_route(trie, ip_hdr->daddr);

			ARP_Entry arp_entry = get_mac_entry(arp_table, arp_table_len, bst_route->next_hop);
			if (!arp_entry) {
				queue_enq(temporar_q, queue_data);
				continue;
			}
			uint8_t *new_dest = arp_entry->mac;
			memcpy(eth_hdr->ether_dhost, new_dest, sizeof(eth_hdr->ether_dhost));

			send_to_link(bst_route->interface, data, queue_data->len);
			free(queue_data->data);
			free(queue_data);
		} else {
			printf("Not IP ether type in queue (not our case)\n");
		}
	}

	while (!queue_empty(temporar_q)) {
		queue_enq(waiting_pakets, queue_deq(temporar_q));
	}
}

void send_icmp_echo_reply(char *buf, size_t len, int interface, ETH_hdr eth_hdr, IP_hdr ip_hdr, ICMP_hdr icmp_hdr) {
	uint16_t old_check = icmp_hdr->checksum;
	icmp_hdr->checksum = 0;
	if (old_check != htons(checksum((uint16_t*) icmp_hdr, ntohs(ip_hdr->tot_len) - sizeof(iphdr)))) {
		printf("Wrong icmp checksum\n");
		return;
	}

	ip_hdr->daddr = ip_hdr->saddr;
	ip_hdr->saddr = string_to_ip(get_interface_ip(interface));
	ip_hdr->ttl = 64;
	ip_hdr->check = 0;
	ip_hdr->check = htons(checksum((uint16_t*) ip_hdr, sizeof(iphdr)));

	uint8_t mac[6];
	memcpy(mac, eth_hdr->ether_shost, 6);
	memcpy(eth_hdr->ether_shost, eth_hdr->ether_dhost, 6);
	memcpy(eth_hdr->ether_dhost, mac, 6);

	icmp_hdr->type = 0;
	icmp_hdr->code = 0;
	icmp_hdr->checksum = htons(checksum((uint16_t*) icmp_hdr, ntohs(ip_hdr->tot_len) - sizeof(iphdr)));
	// identificator and sequence are the same as in request

	send_to_link(interface, buf, len);
}

void send_icmp_msg_error(char *buf, size_t len, int interface, ETH_hdr eth_hdr, IP_hdr ip_hdr,
											uint16_t old_checksum, uint8_t type, uint8_t code) {
	ICMP_hdr icmp_hdr = (ICMP_hdr) (buf + sizeof(ethhdr) + sizeof(iphdr));
	ip_hdr->check = old_checksum;
	char *old_datagram = malloc(sizeof(iphdr) + 8);
	memcpy(old_datagram, ip_hdr, sizeof(iphdr) + 8);

	ip_hdr->daddr = ip_hdr->saddr;
	ip_hdr->saddr = string_to_ip(get_interface_ip(interface));
	ip_hdr->ttl = 64;
	ip_hdr->check = 0;
	uint16_t old_total_len = ntohs(ip_hdr->tot_len);
	// iphdr + icmp + old_iphdr + old_datagram (8 bytes)
	ip_hdr->tot_len = htons(2 * sizeof(iphdr) + sizeof(icmphdr) + 8);
	ip_hdr->protocol = 1;
	ip_hdr->check = htons(checksum((uint16_t*) ip_hdr, sizeof(iphdr)));

	uint8_t mac[6];
	memcpy(mac, eth_hdr->ether_shost, 6);
	memcpy(eth_hdr->ether_shost, eth_hdr->ether_dhost, 6);
	memcpy(eth_hdr->ether_dhost, mac, 6);

	icmp_hdr->type = type;
	icmp_hdr->code = code;

	memcpy((char*) icmp_hdr + sizeof(icmphdr), old_datagram, sizeof(iphdr) + 8);
	icmp_hdr->checksum = 0;
	icmp_hdr->checksum = htons(checksum((uint16_t*) icmp_hdr, ntohs(ip_hdr->tot_len) - sizeof(iphdr)));

	send_to_link(interface, buf, len - old_total_len + ntohs(ip_hdr->tot_len));
	free(old_datagram);
}

void require_mac(RT_Entry bst_route) {
	uint8_t len = sizeof(ethhdr) + sizeof(arphdr);
	char *paket = malloc(len);
	ETH_hdr eth_hdr = (ETH_hdr) paket;
	ARP_hdr arp_hdr = (ARP_hdr) (paket + sizeof(ethhdr));

	// set ethernet parameters
	get_interface_mac(bst_route->interface, eth_hdr->ether_shost);
	memset(eth_hdr->ether_dhost, 0xff, 6);
	eth_hdr->ether_type = htons(ETHERTYPE_ARP);

	// set arp parameters
	arp_hdr->htype = htons(1);
	arp_hdr->ptype = htons(ETHERTYPE_IP);
	arp_hdr->hlen = 6;
	arp_hdr->plen = 4;
	arp_hdr->op = htons(OP_REQUEST);
	get_interface_mac(bst_route->interface, arp_hdr->sha);
	arp_hdr->spa = string_to_ip(get_interface_ip(bst_route->interface));
	memset(arp_hdr->tha, 0xff, 6);
	arp_hdr->tpa = bst_route->next_hop;

	send_to_link(bst_route->interface, paket, len);
	free(paket);
}
