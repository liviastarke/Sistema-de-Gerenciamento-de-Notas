#ifndef __INPUTS_H__
#define __INPUTS_H__ 1

#include <stdio.h>
#include <termios.h>

// var global para reset_term_mode não precisar de argumentos e poder ser chamado com atexit no programa principal
struct termios origSettings;

void reset_term_mode(void){
    tcsetattr(STDIN_FILENO, TCSANOW, &origSettings);
}

/* Update termios-struct local mode flags to not ICANON */
void set_term_noncanon(void){
    struct termios newSetting;
    int failure;

    failure = tcgetattr(STDIN_FILENO, &origSettings); // retorno de 0 se sucesso
    // failure = failure || atexit(reset_term_mode); // 0 ou 0 é 0, única combinação sem erros (PROBLEMA: chama reset_term_mode vezes demais)
    if(failure){
        printf("Houve um erro, abortando modo não canônico...\n");
        exit(EXIT_FAILURE);
    }

    newSetting = origSettings;
    newSetting.c_lflag = newSetting.c_lflag & ~ICANON; // bitwise operators: & = and ; ~ = not
    newSetting.c_cc[VMIN] = 1;  // Mínimo de 1 caracteres para leitura
    newSetting.c_cc[VTIME] = 0;

    tcsetattr(STDIN_FILENO, TCSANOW, &newSetting);
}

int mfgets(char * buffer, int size){ // útil para parsing de entrada de caracteres
    char c;
    int i = 0;
    memset(buffer, 0, size); // zerar buffer
    while ((c = getchar()) != EOF){
        if (c == '\n' || i >= size){
            // if (i <= size-1){
            //     return -1; // erro: é menor que o esperado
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

char wasdg_get(void){ // útil para movimentação em jogos
    char c;
    set_term_noncanon();
    printf("Tecle wasd para mover ou g para guardar: ");
    while((c = getchar()) != EOF){
        printf("\n"); // no modo não canônico, não tem '\n' depois da entrada, é preciso imprimir
        if(c != 'w' && c != 'a' && c != 's' && c != 'd' && c != 'g'){
            printf("Por favor tecle wasd para mover.\n");
        }
        else{
            reset_term_mode();
            return c;
        }
    }
    reset_term_mode();
    return EOF;
}

char canon_wasd_get(void){ // para modo canônico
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