#include <stdlib.h> // malloc, rand e srand
#include <time.h>   // time(NULL)
#include <stdio.h>  // printf, scanf, etc.
#include <string.h> // string operations
#include <unistd.h> // sleep
#include "inputs.h" // incluindo meu próprio header file

struct cell {
    int containsMine;
    int revealed;
    int numNeighbors;
};

// muitos argumentos, voltar para calc neighbors se possível
int check_interval(struct cell **cellmatrix, int size, int cell_i, int cell_j, int i_min, int i_max, int j_min, int j_max){
    int neighbors = 0;
    for(int i = i_min; i <= i_max; i++){
        for(int j = j_min; j <= j_max; j++){
            if (cellmatrix[cell_i+i][cell_j+j].containsMine == 1){
                neighbors++;
            }
        }
    }
    return neighbors;
}

int calc_neighbors(struct cell **cellmatrix, int size, int cell_i, int cell_j){
    // calcula números de células vizinhas com minas (incluindo a própria célula)
    int i_min, i_max, j_min, j_max;
    if (cell_i <= 0){ // código duplicado: passar para função
        i_min = 0;
        i_max = 1;
    }
    else if (cell_i >= size-1){
        i_min = -1;
        i_max = 0;
    }
    else{
        i_min = -1;
        i_max = 1;
    }

    if (cell_j <= 0){
        j_min = 0;
        j_max = 1;
    }
    else if (cell_j >= size-1){
        j_min = -1;
        j_max = 0;
    }
    else{
        j_min = -1;
        j_max = 1;
    }

    return check_interval(cellmatrix, size, cell_i, cell_j, i_min, i_max, j_min, j_max);
    // for(int i = -1; i <= 1; i++){
    //     for(int j = -1; j <= 1; j++){
    //         if (cellmatrix[cell_i+i][cell_j+j].containsMine == 1){ // não pode ser assim, sai do limite do tabuleiro
    //             neighbors++;
    //         }
    //     }
    // }
}

int getrand(){
    // gera aleatorio entre 1 e 0, com uma probabilidade maior de 0
	unsigned int rd = random();
    rd *= random();
    rd %= 2; // 1 se ímpar e 0 se par
    return rd;
}

void init_cell(struct cell **cells, int size){
	for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            cells[i][j].revealed = 0; // all hidden
            cells[i][j].containsMine = getrand();
            cells[i][j].numNeighbors = calc_neighbors(cells, size, i, j);
        }
	}
}

void print_board(struct cell **cells, int size){
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            printf(" ");
            if ((*(*(cells+i)+j)).revealed == 1){
                printf("%d", cells[i][j].containsMine);
            }
            else{
                printf("#");
            }
        }
        printf("\n");
    }
}

void show_menu(){
    printf("Selecione uma opção:\n");
    printf("1. Iniciar novo jogo\n");
    printf("2. Continuar jogo salvo\n");
    printf("3. Exibir instruções\n");
    printf("4. Sair\n");
}

int jogo(int boardsize){
    struct cell **board; // matriz de células
    board = (struct cell **) malloc(boardsize*sizeof(struct cell*));
    for(int i = 0; i < boardsize; i++){
        board[i] = (struct cell *) malloc(boardsize*sizeof(struct cell));
    }
    
    print_board(board, boardsize);
    init_cell(board, boardsize);

    print_board(board, boardsize);

    free(board);
    return 0;
}

int main(){
    srandom(time(NULL)); // inicializar semente para números aleatórios
    int option = 0; // inicialização garante que a condição do while seja verdadeira na primeira vez
    char buffer[6];
    printf("Bem vindo ao CAMPO MINADO\n\n");

    while (option != 4){
        show_menu();
        option = 0;
        mfgets(buffer, 5); // a função deve zerar o buffer toda vez.
        int readsuccess = sscanf(buffer, "%d", &option);
        char c;
        if (!readsuccess || option < 0 || option > 4){
            printf("Valor inválido! Favor digitar um valor válido\n");
            continue;
        }

        switch (option)
        {
        case 1:
            printf("Digite o tamanho do tabuleiro para jogar (mín. 5, máx. 60): ");
            mfgets(buffer, 5);
            int readsuccess = sscanf(buffer, "%d", &option);
            if (!readsuccess || option < 5 || option > 60){
                option = 0;
                printf("Valor inválido! Voltando ao menu principal...\n");
                continue;
            }
            jogo(option);
            break;
        
        case 2:
            printf("2");
            break;
        
        case 3:
            printf("3");
            for (int i = 0; i < 100; i++){
                usleep(10);
                int r = getrand();
                printf("%d ", r);
            }
            break;
        
        case 4:
            printf("Saindo...\n");
            break;

        default:
            printf("Opção inválida! Favor digitar uma opção válida\n");
            break;
        }
        printf("\n-------------------------\n");
    }
    return 0;
}
