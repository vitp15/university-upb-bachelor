#include "utils.h"

// create a new node, type = 0, info = null, double linked
Node createNode() {
	Node nod = (Node) calloc(1, sizeof(node));
	nod->next = nod->prev = nod;
	return nod;
}

// return a copy of orginal Node (next = prev = copy)
Node copy(Node original) {
	Node cpy = createNode();
	cpy->type = original->type;
	cpy->next = cpy->prev = cpy;
	if (original->info) {
		void *info = NULL;
		cpy->info = info;
		if (original->type) {
			int first = 1;
			for (Node parc = (Node) original->info; parc != (Node) original->info || first; parc = parc->next) {
				if (first) {
					first = 0;
				}
				void *info = NULL;
				if (!parc->type) {
					info = calloc(1, sizeof(int));
					*(int*) info = *(int*) parc->info;
				}
				addToSubListTail(cpy, info);
			}
		} else {
			info = calloc(1, sizeof(int));
			*(int*) info = *(int*) original->info;
		}
	}
	return cpy;
}

// add a new cell with info "info" to list
void addToTail(Node *list, void* info) {
	Node new = createNode();
	new->info = info;
	if (*list) {
		new->next = *list;
		new->prev = (*list)->prev;
		(*list)->prev->next = new;
		(*list)->prev = new;
	} else {
		*list = new;
	}
}

// add Node nod to info sublist of "list"
void addNodeToSublistTail(Node list, Node nod) {
	if (!list->info) {
		list->info = nod;
	} else {
		nod->next = (Node) list->info;
		nod->prev = ((Node) list->info)->prev;
		((Node) list->info)->prev->next = nod;
		((Node) list->info)->prev = nod;
	}
}

// add new node with info to info sublist of "list"
void addToSubListTail(Node node, void *info) {
	if (!node->type) {
		free(node->info);
		node->info = NULL;
	}
	addToTail((Node*) &node->info, info);
}

// remove current nod from list and free memory
void removeCurrent(Node *nod) {
	Node to_free = (*nod);
	if ((*nod)->prev == *nod) {
		*nod = NULL;
	} else {
		to_free->next->prev = to_free->prev;
		to_free->prev->next = to_free->next;
	}
	if (to_free->type) {
		freeAll((Node*) &to_free->info, 1);
	} else {
		free(to_free->info);
	}
	free(to_free);
}

// free nod memory (not for case when info is another list)
void freeNod(Node nod) {
	free(nod->info);
	free(nod);
}

// free all Node nod information
void freeAll(Node *nod, int first_in_list) {
	if ((*nod)->type) {
		freeAll((Node*) &(*nod)->info, 1);
	} else {
		free((*nod)->info);
	}
	if (first_in_list) {
		Node next = (*nod)->next;
		for (Node parc = next; parc != (*nod); parc = next) {
			next = parc->next;
			freeAll(&parc, 0);
		}
	}
	free(*nod);
	*nod = NULL;
}

// take information next and prev from original node
void takeNextAndPrev(Node original, Node nod) {
	if (original->next == original) {
		nod->next = nod->prev = nod;
	} else {
		nod->next = original->next;
		nod->prev = original->prev;
		original->next->prev = nod;
		original->prev->next = nod;
	}
}

// print tree in a lisible mode
void printTree(Node nod, int spaces) {
	if (nod->type) {
		printf("\n");
		for (int i = 0; i < spaces; i++) {
			printf(" ");
		}
		switch (nod->type) {
			case 1:
				printf("NOT: ");
				break;
			case 2:
				printf("AND: ");
				break;
			case 3:
				printf("OR: ");
				break;
			default:
				break;
		}
		int first = 1;
		for (Node parc = (Node) nod->info; parc != (Node) nod->info || first; parc = parc->next) {
			if (first) {
				first = 0;
			}
			printTree(parc, spaces + 3);
			if (parc->type && parc->next != (Node) nod->info && !parc->next->type) {
				printf("\n");
				for (int i = 0; i < spaces + 3; i++) {
					printf(" ");
				}
			}
		}
	} else {
		printf("%d ", *(int*) nod->info);
	}
}
