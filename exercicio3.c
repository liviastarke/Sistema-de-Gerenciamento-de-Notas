/* EXERCÍCIO: Imprimir frase em quadro de asteriscos */

#include <stdio.h> /*fgets, fputs, printf, stdin, stdout estão definidos aqui*/
#include <string.h> /* strcmp() está aqui */

#define BLANK 0
#define ASTERISC 1

int printastf(char* message);
int blnk_or_ast(int blank_or_asterisc);
int tables(void);

int main(void){
    // tables(); return 0;
    /*ler frase com fgets, imprimir com fputs*/
    char frase[51]/*50+\0 de fim de string*/;
    fputs("Escreva uma frase! (max. 50 caracteres, sem acentos, pode incluir pontuação e caracteres especiais) ", stdout);
    fgets(frase, sizeof(frase), stdin);
    fputs(frase, stdout);
    fputs("\n", stdout);

    /*quadro de asteriscos*/
    printastf(frase);
    // OU
    /*int i, j, size = 0; for(i = 0; i<sizeof(frase) && frase[i]!='\n'; i++){size++;}printf("o tamanho é %d\n", size); for(i = 0; i<60; i++) fputs("*", stdout); fputs("\n*", stdout); for(i = 0; i<(60-2); i++) fputs(" ", stdout); fputs("*\n", stdout); for(i = 0; i<60; i++){if(i == (60-size)/2){for(j = 0; j<size; j++) printf("%c", frase[j]); i = i+size-1;} else if(i == 0 || i == 59){fputs("*", stdout);}else{fputs(" ", stdout);}} fputs("\n*", stdout); for(i = 0; i<(60-2); i++) fputs(" ", stdout); fputs("*\n", stdout); for(i = 0; i<60; i++) fputs("*", stdout); fputs("\n", stdout);*/
    return 0;
}

int printastf(char* message){
    int i, j, size;

    size = strlen(message)-1;

    blnk_or_ast(ASTERISC);
    blnk_or_ast(BLANK);

    for(i = 0; i<60; i++){
        if(i == (60-size)/2){
            for(j = 0; j<size; j++)
                printf("%c", message[j]);
            i = i+size-1;
        }
        else if(i == 0 || i == 59)
            fputs("*", stdout);
        else
            fputs(" ", stdout);
    }

    blnk_or_ast(BLANK);
    blnk_or_ast(ASTERISC);
    printf("\n");

    return 0;
}

int blnk_or_ast(int choice){
    int i;
    if(choice == ASTERISC){
        for(i = 0; i<60; i++)
            fputs("*", stdout);
        return 0;
    }
    else if(choice == BLANK){
        fputs("\n*", stdout);
        for(i = 0; i<(60-2); i++)
            fputs(" ", stdout);
        fputs("*\n", stdout);
        return 1;
    }
    else
        return 2;
}
/* Exercícios 3, 4 e 5 */
int tables(void){
    char nome[20];
    int idade;
    char curso[30];

    //scanf("%s", &nome); acaba quando tem espaço
    fputs("Digite seu curso: ", stdout);
    fgets(curso, sizeof(curso), stdin);
    fputs("Digite seu nome: ", stdout);
    fgets(nome, sizeof(nome), stdin);
    fputs("Digite seu idade: ", stdout);
    scanf("%d", &idade);

    nome[strlen(nome)-1] = '\0';
    curso[strlen(curso)-1] = '\0';

    fputs("Nome: ", stdout);
    fputs(nome, stdout);
    fputs("\nIdade: ", stdout);
    printf("%d", idade);
    fputs("\nCurso: ", stdout);
    fputs(curso, stdout);
    fputs("\n", stdout);
    return 0;
}
