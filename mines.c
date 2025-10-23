#include <stdio.h>
#include <string.h>
#include "inputs.h"

struct cell {
    int containsMine;
    int revealed;
    int numNeighbors;
};
void show_menu(){
    printf("Selecione uma opção:\n");
    printf("1. Iniciar novo jogo\n");
    printf("2. Continuar jogo salvo\n");
    printf("3. Exibir instruções\n");
    printf("4. Sair\n");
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