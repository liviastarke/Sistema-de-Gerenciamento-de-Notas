#include <stdio.h>
#include <string.h>
#include "inputs.h" // incluindo meu próprio header files

struct cell {
    int containsMine;
    int revealed;
    int numNeighbors;
};

int calc_neighbors(struct cell **cellmatrix, int size, int cell_x, int cell_y){
	// calcula números de células vizinhas com minas
}

int getrand(){
	// gera aleatorio entre 1 e 0, com um peso maior para 0
}

void init_cell(struct cell* cells, int size){
	for(int i = 0; i < size; i++){
		cells[i].revealed = 0; // all hidden
		cells[i].containsMine = getrand();
	}
}

void show_menu(){
    printf("Selecione uma opção:\n");
    printf("1. Iniciar novo jogo\n");
    printf("2. Continuar jogo salvo\n");
    printf("3. Exibir instruções\n");
    printf("4. Sair\n");
}

int jogo(){
    struct cell **board; // matriz de células
}

int main(){
    int option = 0; // inicialização garante que a condição do while seja verdadeira na primeira vez
    char buffer[6];
    printf("Bem vindo ao CAMPO MINADO\n\n");

    while (option != 4){
        show_menu();
        memset(buffer, 0, 5);
        option = -1;
        mfgets(buffer, 5);
        int readsuccess = sscanf(buffer, "%d", &option);
        char c;
        if (!readsuccess || option < 0 || option > 4){
            printf("Valor inválido! Favor digitar um valor válido\n");
            continue;
        }

        switch (option)
        {
        case 1:
            printf("1");
            break;
        
        case 2:
            printf("2");
            break;
        
        case 3:
            printf("3");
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
