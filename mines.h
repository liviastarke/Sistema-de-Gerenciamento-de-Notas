#ifndef __MINES_H__
#define __MINES_H__

struct cell {
    int containsMine;
    int revealed;
    int numNeighbors;
};

struct coord {
    int i;
    int j;
};

/* ALOCAÇÃO DINÂMICA */

void check_alloc_err(void *);
struct cell **alloc_board(int size);

/* JOGO E SALVAMENTO */

int  new_game(int boardsize);
int  jogo(struct cell **board, int boardsize, struct coord  player, int score);
int  save(struct cell **board, int boardsize, struct coord *player, int score);
int  load_save(void);

/* ARQUIVO */

int file_write(void* item, ssize_t size, ssize_t nmenb, FILE* file);
int file_read(void* item, ssize_t size, ssize_t nmenb, FILE* file);

/* INICIALIZAÇÃO DO TABULEIRO */

void check_board_limits(int cell_location, int boardsize, int *lower_bound, int *upper_bound);
int  calc_neighbors(struct cell **board, int boardsize, int cell_i, int cell_j);
int  getrand(void);
void init_cell(struct cell **board, int boardsize);

/* MOSTRAR TABULEIRO */

void display_neighbors(struct cell cell, int score);
void print_board(struct cell **board, int boardsize, struct coord player, int score);

/* INTERAÇÃO COM O USUÁRIO */

void show_menu(void);
int  move(struct coord *entity, struct cell **board, int boardsize, int score);

#endif