#include "utils.h"

// read data from input file and return a Node with them
Node toSat(FILE *in, FILE *out, int *inputs_nr) {
	int output_idx = 0, result = 0, nr = 0;
	char used[100] = {0};
	char cond[4] = {0};
	Node outputs[100] = {NULL};
	fscanf(in, "%d %d\n", inputs_nr, &output_idx);
	while (result != -1) {
		memset(cond, 0, 4);
		fscanf(in, "%s", cond);
		Node nod = createNode();
		if (!strcmp(cond, "NOT")) {
			nod->type = 1;
		} else if (!strcmp(cond, "AND")) {
			nod->type = 2;
		} else if (!strcmp(cond, "OR")) {
			nod->type = 3;
		}
		while ((result = fscanf(in, "%d", &nr)) && result != -1) {
			int *info = calloc(1, sizeof(int));
			*info = nr;
			addToSubListTail(nod, info);
		}
		removeCurrent(&((Node) nod->info)->prev);
		outputs[nr - *inputs_nr - 1] = nod;
	}
	Node final = treeFromOutput(outputs[output_idx - *inputs_nr - 1], outputs, used, *inputs_nr);
	for (int i = 0; i < output_idx - *inputs_nr - 1; i++) {
		freeAll(&outputs[i], 1);
	}
	return final;
}

// Make a tree from readed data
Node treeFromOutput(Node nod, Node *all, char *used, int inputs_nr) {
	if (nod->type) {
		char first = 1;
		for (Node parc = (Node) nod->info; parc != (Node) nod->info || first; parc = parc->next) {
			if (!parc->type && (*((int*) parc->info) - inputs_nr - 1) >= 0 &&
										all[*((int*) parc->info) - inputs_nr - 1]) {
				Node to_free = parc;
				Node subNod = copy(all[*((int*) parc->info) - inputs_nr - 1]);
				if (parc->next != parc) {
					subNod->next = parc->next;
					subNod->prev = parc->prev;
					parc->next->prev = subNod;
					parc->prev->next = subNod;
				}
				parc = treeFromOutput(subNod, all, used, inputs_nr);
				if (first) {
					nod->info = parc;
				}
				freeNod(to_free);
			}
			if (first) {
				first = 0;
			}
		}
	}
	return nod;
}
