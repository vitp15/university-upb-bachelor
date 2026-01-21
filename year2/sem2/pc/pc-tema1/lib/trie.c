#include "utils.h"

TrieNode empty_trie() {
    // because calloc all values will be NULL
    return calloc(1, sizeof(trie_node));
}

void insert_RT(TrieNode trie, struct route_table_entry *rt_entry) {
    // mask and ip addreses are in network order
    uint32_t path = rt_entry->prefix & rt_entry->mask;
    TrieNode parc = trie;
    // go in tree only number of bits that mask give
    for (uint8_t i = 0; (1 << i) & rt_entry->mask && i < 32; i++) {
        if ((1 << i) & path) {
            // is byte one
            if (parc->one) {
                parc = parc->one;
            } else {
                parc = parc->one = empty_trie();
            }
        } else {
            if (parc->zero) {
                parc = parc->zero;
            } else {
                parc = parc->zero = empty_trie();
            }
        }
    }
    parc->rt_entry = rt_entry;
}

TrieNode create_trie_from_rtable(struct route_table_entry *rtable, uint32_t rtable_len) {
    TrieNode trie = empty_trie();
    for (uint32_t i = 0; i < rtable_len; i++) {
        insert_RT(trie, &rtable[i]);
    }
    return trie;
}

struct route_table_entry *best_route(TrieNode trie, uint32_t ip) {
    // ip in network order
    TrieNode parc = trie;
    struct route_table_entry *lpm = parc->rt_entry;
    // <= 32 to check if the las node also has rt_entry
    for (uint8_t i = 0; i <= 32 && parc; i++) {
        if (parc->rt_entry) {
            lpm = parc->rt_entry;
        }
        if ((1 << i) & ip) {
            // is byte one
            parc = parc->one;
        } else {
            parc = parc->zero;
        }
    }
    return lpm;
}

void free_trie(TrieNode trie) {
    queue q = queue_create();
    queue_enq(q, trie);
    while (!queue_empty(q)) {
        TrieNode el = (TrieNode) queue_deq(q);
        if (el->zero) {
           queue_enq(q, el->zero); 
        }
        if (el->one) {
           queue_enq(q, el->one); 
        }
        free(el);
    }
}
