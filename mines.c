#include <stdlib.h> // malloc, rand e srand
#include <time.h>   // time(NULL)
#include <stdio.h>  // printf, scanf, etc.
#include <string.h> // string operations
#include <unistd.h> // sleep
#include "inputs.h" // incluindo meu próprio header file
#include "mines.h"  // declarações das funções para não precisar colocá-las em ordem

/* FUNÇÕES DE SALVAMENTO */

int save(struct cell **board, int boardsize, struct coord *playerPos, int score){
	FILE* file;
	file = fopen("save.mines", "w"); 
	if (file == NULL){
		printf("Não foi possível salvar o jogo atual!\n");
        return EXIT_FAILURE;
    }

	/* Escrever no arquivo */
    int itenswritten = fwrite(&boardsize, sizeof(int), 1, file);
    if(itenswritten != (1)){
        printf("Não foi possível gravar o arquivo!\n");
        return EXIT_FAILURE; // EXIT_FAILURE = 1
    }

    itenswritten = fwrite(&score, sizeof(int), 1, file);
    if(itenswritten != (1)){
        printf("Não foi possível gravar o arquivo!\n");
        return EXIT_FAILURE;
    }

    for(int i = 0; i < boardsize; i++){
        itenswritten = fwrite(board[i], sizeof(struct cell), boardsize, file);
        if(itenswritten != (boardsize)){
            printf("Não foi possível gravar o arquivo!\n");
            return EXIT_FAILURE;
        }
    }

    itenswritten = fwrite(playerPos, sizeof(struct coord), 1, file);
    if(itenswritten != (1)){
        printf("Não foi possível gravar o arquivo!\n");
        return EXIT_FAILURE;
    }

	/* Fechar o arquivo */
	if(fclose(file) == EOF){
        printf("Foi detectado um erro, o arquivo pode não ter sido salvo corretamente.\n");
		return EXIT_FAILURE;
    }
    return EXIT_SUCCESS; // EXIT_SUCCESS = 0
}

int load_save(){
	FILE* file;
	file = fopen("save.mines", "r"); 
	if (file == NULL){
		printf("Não foi possível carregar o jogo salvo, verifique se o arquivo existe.\n");
        return EXIT_FAILURE;
    }

	/* Ler o arquivo */
    int boardsize, score;
    struct cell **board;
    struct coord playerPos;

    int itensread = fread(&boardsize, sizeof(int), 1, file);
    if(itensread != 1){
		printf("Não foi possível ler o arquivo!\n");
		return EXIT_FAILURE; // EXIT_FAILURE = 1
	}

    itensread = fread(&score, sizeof(int), 1, file);
    if(itensread != 1){
		printf("Não foi possível ler o arquivo!\n");
		return EXIT_FAILURE;
	}

    board = alloc_board(boardsize);

    for(int i = 0; i < boardsize; i++){
        itensread = fread(board[i], sizeof(struct cell), boardsize, file);
        if(itensread != (boardsize)){
            printf("Não foi possível ler o arquivo!\n");
		    return EXIT_FAILURE;
        }
    }

    itensread = fread(&playerPos, sizeof(struct coord), 1, file);
	if(itensread != 1){
		printf("Não foi possível ler o arquivo!\n");
		return EXIT_FAILURE;
	}

	/* Fechar o arquivo */
	if(fclose(file) == EOF){
        printf("Foi detectado um erro, o arquivo pode não ter sido fechado corretamente.\n");
		return EXIT_FAILURE;
    }

    jogo(board, boardsize, playerPos, score);

    return EXIT_SUCCESS; // EXIT_SUCCESS = 0
}


/* FUNÇÕES DE INICIALIZAÇÃO E FUNCIONALIDADE DO TABULEIRO */

/* @brief Dada uma localização no tabuleiro e seu tamanho (int location e int boardsize),
    checa o intervalo de valores válidos dentro dos limites do tabuleiro em uma dimensão
    em relação à localização da célula nos endereços de lower_bound e upper_bound       */
void check_board_limits(int cell_location, int boardsize, int *lower_bound, int *upper_bound){
    if (cell_location <= 0){
        *lower_bound = 0;
        *upper_bound = 1;
    }
    else if (cell_location >= boardsize-1){
        *lower_bound = -1;
        *upper_bound = 0;
    }
    else{
        *lower_bound = -1;
        *upper_bound = 1;
    }
}

/* Calcula o número de células vizinhas com minas (inclui a própria célula) */
int calc_neighbors(struct cell **cellmatrix, int size, int cell_i, int cell_j){
    int neighbors = 0, i_min, i_max, j_min, j_max;

    check_board_limits(cell_i, size, &i_min, &i_max);
    check_board_limits(cell_j, size, &j_min, &j_max);

    for(int i = i_min; i <= i_max; i++){
        for(int j = j_min; j <= j_max; j++){
            if (cellmatrix[cell_i+i][cell_j+j].containsMine == 1){
                neighbors++;
            }
        }
    }
    return neighbors;
}

/* Gera aleatorio entre 1 e 0, com uma probabilidade maior de 0 */
int getrand(){
	unsigned int rd = random();
    rd *= random();
    rd %= 2; // 1 se ímpar e 0 se par
    return rd;
}

void init_cell(struct cell **cells, int size){
	for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            cells[i][j].revealed = 0; // 0 for all hidden
            cells[i][j].containsMine = getrand();
        }
	}
    int goal = size - 1;
    cells[0][0].revealed = 1;           // mostrar célula inicial
    cells[0][0].containsMine = 0;       // não explodir antes do jogo começar
    cells[goal][goal].containsMine = 0; // sem minas na casa final (opcional)

    // Calcular células vizinhas que contém minas só após colocar as minas nas células!
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            cells[i][j].numNeighbors = calc_neighbors(cells, size, i, j);
        }
    }
}

int calc_mines(struct cell **board, int boardsize){
    int num_mines = 0;
    for (int i = 0; i < boardsize; i++){
        for (int j = 0; j < boardsize; j++){
            if (board[i][j].containsMine == 1){
                num_mines++;
            }
        }
    }
    return num_mines;
}

void display_neighbors(struct cell cell, int score){
    printf("Há %d minas perto de você", cell.numNeighbors);
    printf("\tScore: %d\n", score);
}

/* @brief   @param cells tabuleiro (matriz de células)
            @param size tamanho do tabuleiro
            @param loc posição do jogador               */
void print_board(struct cell **cells, int size, struct coord loc, int score){
    int goal = size - 1;
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            printf(" ");
            if ((*(*(cells+i)+j)).revealed == 1){
                if (cells[i][j].containsMine){
                        printf("🯀"); // mine (highest priority)
                    }
                else{
                    if (loc.i == i && loc.j == j){
                        printf("🯅"); // player
                    }
                    else{
                        printf("🮮"); // safe square (only if not mine and not player)
                    }
                }
            }
            else{
                if (i == goal && j == goal){
                    printf("🮶"); // goal / exit
                }
                else{
                    printf("🮿"); // hidden square
                }
            }
        }
        printf("\n");
    }
    display_neighbors(cells[loc.i][loc.j], score);
}

int move(struct coord *entity, struct cell **board, int boardsize, int score){
    char direction = wasdg_get(); // return w, a, s or d. Insistir se não for válido

    struct coord decrement, increment;
    check_board_limits(entity->i, boardsize, &decrement.i, &increment.i);
    check_board_limits(entity->j, boardsize, &decrement.j, &increment.j);
    switch (direction)
    {
    case 'w':
        entity->i += decrement.i; // se estiver fora do tabluleiro decrement.i é 0
        break;

    case 's':
        entity->i += increment.i;
        break;

    case 'a':
        entity->j += decrement.j;
        break;

    case 'd':
        entity->j += increment.j;
        break;

    case 'g':
        printf("Salvando...\n");
        save(board, boardsize, entity, score);
        break;

    default:
        break;
    }
}

/* FUNÇÕES GERAIS */
void show_menu(){
    printf("Selecione uma opção:\n");
    printf("1. Iniciar novo jogo\n");
    printf("2. Continuar jogo salvo\n");
    printf("3. Exibir instruções\n");
    printf("4. Sair\n");
}

/* FUNÇÕES DE ALOCAÇÃO DO TABULEIRO */

void check_alloc_err(void *pointer){
    if (pointer == NULL){
        printf("Foi detectado um erro, não foi possível criar o tabuleiro.\n");
        exit(EXIT_FAILURE); // terminar o programa com erro
    }
}

struct cell **alloc_board(int boardsize){
    struct cell **ptr = (struct cell **) malloc(boardsize*sizeof(struct cell*)); 
    check_alloc_err(ptr);

    for(int i = 0; i < boardsize; i++){
        ptr[i] = (struct cell *) malloc(boardsize*sizeof(struct cell));
        check_alloc_err(ptr[i]); // checar erro a cada alocação
    }
    return ptr;
}

/* IMPLEMENTAÇÃO ALTERNATIVA: ARGUMENTOS POR REFERÊNCIA COM TRIPLO PONTEIRO *
/                                                                           *
/   ptr é um ponteiro para board, que deve receber o ponteiro para a região *
/   de memória alocada para os ponteiros de cada linha do tabuleiro.        */

// void alloc_board(struct cell ***ptr, int boardsize){
//     *(ptr) = (struct cell **) malloc(boardsize*sizeof(struct cell*)); // *(ptr) = board da outra função
//     check_alloc_err(*(ptr));
//     for(int i = 0; i < boardsize; i++){
//         *(*(ptr)+i) = (struct cell *) malloc(boardsize*sizeof(struct cell));
//         check_alloc_err(*(*(ptr)+i)); // checar erro a cada alocação
//     }
// }


int new_game(int boardsize){

    /* INICIALIZAÇÃO DO TABULEIRO */
    struct cell **board; // matriz de células
    board = alloc_board(boardsize);
    init_cell(board, boardsize);

    /* INICIALIZAÇÃO DO JOGADOR */
    struct coord init = {0, 0}; // célula de início
    struct coord player = init;
    int score = 1;
    jogo(board, boardsize, player, score);
}

int jogo(struct cell **board, int boardsize, struct coord player, int score){

    struct coord goal = {boardsize-1, boardsize-1}; // célula de fim do jogo
    int explode = 0, win = 0;

    print_board(board, boardsize, player, score);

    /* GAME LOOP */
    atexit(reset_term_mode); // para voltar ao modo canônico caso o programa seja terminado no meio do wasg_get(), não sei se é realmente necessário
    while (!explode && !win){
        move(&player, board, boardsize, score);                    // mover
        if (board[player.i][player.j].revealed == 0){
            board[player.i][player.j].revealed = 1;         // revelar célula
            score++;
        }
        explode = board[player.i][player.j].containsMine;   // explodir
        if (player.i == goal.i && player.j == goal.j){      // ganhar
            win = 1;
        }
        print_board(board, boardsize, player, score);       // refresh
    }

    if (win){
        printf("Você venceu!\n"); // se você vencer e explodir, é uma vitória
        if (score == (boardsize*boardsize - calc_mines(board, boardsize))){
            printf("BÔNUS! Você descobriu todas as células do tabuleiro!!!\n");
        }
    }
    else{
        score--;    // A célula com mina não conta como ponto
        printf("Você morreu!\n");
    }

    /* REVEAL ALL CELLS */
    for (int i = 0; i < boardsize; i++){
        for (int j = 0; j < boardsize; j++){
            board[i][j].revealed = 1;
        }
    }
    print_board(board, boardsize, player, score);

    free(board);
    return 0;
}

int main(){
    srandom(time(NULL)); // inicializar semente para geração de números aleatórios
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
            new_game(option);
            break;
        
        case 2:
            load_save();
            break;
        
        case 3:
            printf("\n---------------------------------------------------------------------------\n");
            printf("Bem vindo ao jogo MINES\n\n");
            printf("MINES é um jogo de campo minado feito com base no jogo MINEHUNT da calculadora HP50g.\n");
            printf("\nCOMO JOGAR:\n\n");
            printf("- Use as teclas WASD para se mover.\n");
            printf("\tW para cima\n\tA para a esquerda\n\tS para baixo\n\tD para a direita\n");
            printf("- Seu objetivo é chegar ao canto oposto do tabuleiro marcado com 🮶 sem explodir.\n");
            printf("- A cada momento a informação de quantas minas há nas proximidades é exibida no canto inferior esquerdo.\n");
            printf("  A contagem é feita nas direções ortogonais ou diagonais, como o movimento de um rei no xadrez.\n");
            printf("\n\t\t🮿 🮿 🮿\n\t\t🮿 🯅 🮿\n\t\t🮿 🮿 🮿\n\n");
            printf("- Use a lógica para evitar as casas com minas! Se você se mover para uma casa com uma mina, você perde o jogo.\n");
            printf("  Mas fique tranquilo! Você pode salvar o jogo a qualquer momento e tentar novamente, ou iniciar um novo jogo.\n");
            printf("- O jogo termina quando você chegar à casa marcada com 🮶 ou pisar em uma mina 🯀 .\n");
            printf("\nDivirta-se e boa sorte!\n");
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
