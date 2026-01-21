/* Plămădeală Vadim - 314CBa */
#include "functions.h"

/* Move current position at first charcter form left in banda 
that equals with chr, return 1 if succed and 0 if not */
int move_left_at_chr(Banda banda, char chr) {
    int founded = 0;
    for (Lista parcurgere = banda->crt; parcurgere != banda->lista;
                                        parcurgere = parcurgere->pre) {
        if (parcurgere->val == chr) {
            banda->crt = parcurgere;
            founded = 1;
            break;
        }
    }
    return founded;
}

/* Move current position at first charcter from right 
from banda that equals with chr, return 1 if succed and 0 if not */
int move_right_at_chr(Banda banda, char chr) {
    int moved = 0;
    for (; banda->crt->urm; banda->crt = banda->crt->urm) {
        if (banda->crt->val == chr) {
            moved = 1;
            break;
        }
    }
    if (!moved && banda->crt->val != chr) {
        banda->crt->urm = createCelula('#');
        if (!banda->crt->urm) {
            return 0;
        }
        banda->crt->urm->pre = banda->crt;
        banda->crt = banda->crt->urm;
    }
    return 1;
}
