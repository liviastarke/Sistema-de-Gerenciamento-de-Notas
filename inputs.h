#ifndef __INPUTS_H__
#define __INPUTS_H__ 1

#include <stdio.h>

int mfgets(char * buffer, int size){ // útil para parsing de entrada de caracteres
    char c;
    int i = 0;
    memset(buffer, 0, size); // zerar buffer
    while ((c = getchar()) != EOF){
        if (c == '\n' || i >= size){
            // if (i <= size-1){
            //     return -1; // erro é menor que o esperado
            // }
            if (c != '\n') {
                while(getchar() != '\n'); // limpar buffer, há um break antes de getchar consumir o '\n'
                return 1; // erro: é maior que o esperado
            }
            break;
        }
        buffer[i] = c;
        i++;
    }
    return 0;
}

char wasd_get(void){ // útil para movimentação em jogos
    char c;
    printf("Tecle wasd e então ENTER para mover: ");
    while((c = getchar()) != EOF){
        if(c != 'w' && c != 'a' && c != 's' && c != 'd'){
            printf("Por favor tecle wasd para mover.\n");
            while(getchar() != '\n'); // limpar buffer
        }
        else{
            while(getchar() != '\n'); // limpar buffer
            return c;
        }
    }
    return EOF;
}

#endif