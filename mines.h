#ifndef __mines_h__
#define __mines_h__ 1

struct cell {
    int containsMine;
    int revealed;
    int numNeighbors;
};

struct coord {
    int i;
    int j;
};

int jogo(struct cell **, int, struct coord);
void check_alloc_err(void *);
struct cell **alloc_board(int);
#endif