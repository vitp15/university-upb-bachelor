#include "utils.h"

typedef struct trie_node {
    struct trie_node* zero;
    struct trie_node* one;
    struct route_table_entry *rt_entry;
} *TrieNode, trie_node;

/* Return an empty trie */
TrieNode empty_trie();

/* Insert route entry in trie */
void insert_RT(TrieNode trie, struct route_table_entry *rt_entry);

/* Return a trie created from all route table */
TrieNode create_trie_from_rtable(struct route_table_entry *rtable, uint32_t rtable_len);

/* Search best route for given ip in trie */
struct route_table_entry *best_route(TrieNode trie, uint32_t ip);

/* Free tree data (only tree nodes, route_entrys from them not) */
void free_trie(TrieNode trie);
