#pragma once
#include "utils.h"

typedef struct node {
	/*
	0 - input
	1 - not
	2 - and
	3 - or
	*/
	char type;
	struct node *next;
	struct node *prev;
	/*
	if type is 0 and integer value of node
	else a Node
	*/
	void *info;
} node, *Node;

Node createNode();
Node copy(Node original);
void addToTail(Node *list, void* info);
void addNodeToSublistTail(Node list, Node nod);
void addToSubListTail(Node node, void *info);
void removeCurrent(Node *nod);
void freeAll(Node *nod, int first_in_list);
void freeNod(Node nod);
void takeNextAndPrev(Node original, Node nod);
void printTree(Node nod, int spaces);
