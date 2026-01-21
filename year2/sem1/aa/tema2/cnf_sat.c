#include "utils.h"

// main function to write in output file cnf sat format
void writeCnfSat(Node nod, int inputs, FILE *out) {
	int nextIdx = inputs + 1;
	int clauses = 0;
	nod = negate(nod);
	// printTree(nod, 0);
	// printf("\n\n");
	nod = subExpressOrrs(nod);
	// printTree(nod, 0);
	// printf("\n\n");
	nod = satToCnfSat(nod, &nextIdx, &clauses);
	// printTree(nod, 0);
	// printf("\n\n");
	fprintf(out, "p cnf %d %d\n", nextIdx - 1, clauses);
	writeAsCnfSat(nod, out);
}

// concretly function that write result
// asume that we negate expresion and remain only negated inputs
void writeAsCnfSat(Node nod, FILE *out) {
	int first = 1;
	if (nod->type == 0) {
		fprintf(out, "%d 0\n", *(int*) nod->info);
	} else if (nod->type == 1) {
		fprintf(out, "-%d 0\n", *(int*) ((Node) nod->info)->info);
	} else if (nod->type == 2) {
		for (Node parc = (Node) nod->info; parc != (Node) nod->info || first; parc = parc->next) {
			writeAsCnfSat(parc, out);
			if (first) {
				first = 0;
			}
		}
	} else if (nod->type == 3) {
		for (Node parc = (Node) nod->info; parc != (Node) nod->info || first; parc = parc->next) {
			if (first) {
				first = 0;
			}
			if (parc->type == 0) {
				fprintf(out, "%d ", *(int*) parc->info);
			} else if (parc->type == 1) {
				fprintf(out, "-%d ", *(int*) ((Node) parc->info)->info);
			}
		}
		fprintf(out, "0\n");
	}
}

// perform negation to tree starting from nod
Node negate(Node nod) {
	if (nod->type == 1) {
		nod = negateNod(nod);
	}
	if (nod->type) {
		int first = 1;
		for (Node parc = (Node) nod->info; parc != (Node) nod->info || first; parc = parc->next) {
			parc = negate(parc);
			if (first) {
				nod->info = parc;
				first = 0;
			}
		}
	}
	return nod;
}

// perform negation to a currently nod
Node negateNod(Node nod) {
	Node subNod = (Node) nod->info;
	if (subNod->type == 0) {
		return nod;
	} else if (subNod->type == 1) {
		Node subSubNod = (Node) subNod->info;
		takeNextAndPrev(nod, subSubNod);
		free(nod);
		free(subNod);
		return subSubNod;
	} else if (subNod->type == 2) {
		subNod->type = 3;
	} else if (subNod->type == 3) {
		subNod->type = 2;
	}
	int first = 1;
	Node aux = createNode();
	Node next = NULL;
	for (Node parc = (Node) subNod->info; parc != (Node) subNod->info || first; parc = next) {
		if (first) {
			first = 0;
		}
		Node new = createNode();
		new->info = parc;
		next = parc->next;
		parc->next = parc->prev = parc;
		new->type = 1;
		addNodeToSublistTail(aux, new);
	}
	subNod->info = aux->info;
	free(aux);
	takeNextAndPrev(nod, subNod);
	free(nod);
	return subNod;
}

// make orrs in smaller subexpresions with maximum 2 inputs
Node subExpressOrrs(Node nod) {
	if (nod->type) {
		if (nod->type == 3) {
			nod = divideOrr(nod);
		}
		int first = 1;
		for (Node parc = (Node) nod->info; parc != (Node) nod->info || first; parc = parc->next) {
			parc = subExpressOrrs(parc);
			if (first) {
				nod->info = parc;
				first = 0;
			}
		}
	}
	return nod;
}

// divide Orr in 2 subexpresions (ex: E1 v E2 v E3 v E4 = E1 v (E2 v E3 v E4))
Node divideOrr(Node nod) {
	Node subNod = (Node) nod->info;
	if (subNod->next->next != subNod) {
		Node newOr = createNode();
		newOr->type = 3;
		Node newOrInfo = subNod->next;
		newOrInfo->prev = subNod->prev;
		subNod->prev->next = newOrInfo;
		subNod->prev = subNod->next = newOr;
		newOr->prev = newOr->next = subNod;
		newOr->info = (void*) newOrInfo;
	}
	return nod;
}

// perform sat reduction to cnf sat
Node satToCnfSat(Node nod, int *nextIdx, int *clauses) {
	// because before this we make all negations to be only on variables
	if (nod->type == 2 || nod->type == 3) {
		int first = 1;
		for (Node parc = (Node) nod->info; parc != (Node) nod->info || first; parc = parc->next) {
			parc = satToCnfSat(parc, nextIdx, clauses);
			if (first) {
				nod->info = parc;
				first = 0;
			}
		}
		if (nod->type == 3) {
			nod = reduceOrCnfSat(nod, *nextIdx);
			(*nextIdx)++;
		}
	} else {
		(*clauses)++;
	}
	return nod;
}

// Reduce all orrs (ex: E1 v E2 = (E1 v E3) ^ (E2 v -E3))
// asumme that we divvided all orrs to be with only 2 inputs
Node reduceOrCnfSat(Node nod, int nextIdx) {
	nod->type = 2;
	nod->info = addOr((Node) nod->info, nextIdx, 0);
	((Node) nod->info)->next = addOr(((Node) nod->info)->next, nextIdx, 1);
	return nod;
}

// add a val negated or not to Orr (if Or dont exist create it)
Node addOr(Node nod, int val, char negate) {
	if (nod->type == 0 || nod->type == 1) {
		Node newOr = createNode();
		if (nod->next != nod) {
			newOr->next = nod->next;
			newOr->prev = nod->prev;
			nod->next->prev = newOr;
			nod->prev->next = newOr;
		}
		nod->next = nod->prev = nod;
		newOr->type = 3;
		addNodeToSublistTail(newOr, nod);
		void *info = calloc(1, sizeof(int));
		*(int*) info = val;
		Node new = createNode();
		new->info = info;
		if (negate) {
			Node negation = createNode();
			negation->type = 1;
			negation->info = (void*) new;
			new = negation;
		}
		addNodeToSublistTail(newOr, new);
		return newOr;
	} else if (nod->type == 2) {
		int first = 1;
		for (Node parc = (Node) nod->info; parc != (Node) nod->info || first; parc = parc->next) {
			parc = addOr(parc, val, negate);
			if (first) {
				nod->info = parc;
				first = 0;
			}
		}
	} else if (nod->type == 3) {
		void *info = calloc(1, sizeof(int));
		*(int*) info = val;
		Node new = createNode();
		new->info = info;
		if (negate) {
			Node negation = createNode();
			negation->type = 1;
			negation->info = (void*) new;
			new = negation;
		}
		addNodeToSublistTail(nod, new);
	}
	return nod;
}
