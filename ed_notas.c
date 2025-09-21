/*  1º Estudo Dirigido: "Sistema Nota10"                     *
                                                             *
    Requisitos:                                              *
        Cadastre os alunos e suas respectivas notas; (feito) *
        Calcule as médias;                                   *
        Classifique alunos: aprovado, recuperação, reprovado;*
        Apresente um ranking das melhores médias.            *
                                                             *
    Sistema totalmente em C ou C++, com variáveis, vetores,  *
    matrizes, strings, comandos condicionais e de repetição. */

#include <stdio.h>
#include <string.h>

/* Preenche os arrays com os dados de cadastro */
int get(int size, int namesize, char (*nomes)[namesize], int gradessize, float (*notas)[gradessize], int *matricula);

/* Mostra todos os dados cadastrados */
int put(int size, int namesize, char (*nomes)[namesize], int gradessize, float (*notas)[gradessize], int *matricula);

/* Calcula média e aprovações */
float med(int size, float *notas);
int status(float nota_media);

/* Arranja um array em ordem crescente, armazena as mudanças na ordem       *
em uma lista para que a ordem possa ser usada em outros arrays relacionados */
int sort(int size, float *array, int *order);


/* SISTEMA DE GERENCIAMENTO DE NOTAS */
int main(){

    /* Alocamento de memória usando VLA */
    int ch, alunos, cadastros;
    printf("Por favor digite o número de alunos a serem cadastrados: ");
    scanf("%d", &alunos);
    while (ch=getchar() != '\n' && ch != EOF); // limpar buffer depois de scanf
    printf("Alocando memória para %d cadastros...\n\n", alunos);

    // Variable length arrays (may not be initialized in declaration)
    char nomes[alunos][50]; // nome máximo: 50 caracteres
    float notas[alunos][4]; // notas de 4 provas
    float medias[alunos];
    int matricula[alunos]; // número de matrícula
    
    //printf("Tamanho de nome %lu\n", sizeof(nomes));//mostra memória alocada em bytes
    int i, j;

    /* Variáveis de controle do tamanho dos vetores */
    int tamanhonota = sizeof(notas[0])/sizeof(notas[0][0]);
    int tamanhonome = sizeof(nomes[0]);

    /* Cadastro */
    cadastros = get(alunos, tamanhonome, nomes, tamanhonota, notas, matricula);
    if (cadastros == -1){
        /* Se return -1 em get, todo o espaço disponível foi utilizado */
        printf("\nOoops, parece que seu espaço de memória acabou.\n"); //Gostaria de alocar mais espaço?
        cadastros = alunos;
    }
    printf("\nFim do cadastro.\n\n");

    /* Médias e classificação */
    printf("Calculando médias...\nAnalisando dados...\n");
    for (i = 0; i<cadastros; i++){
        printf("Processando dados de aluno %s", nomes[i]);
        medias[i] = med(tamanhonota, notas[i]);
    }
    printf("\nFim.\n\n");
    
    /* Ordenar notas em ordem crescente */
    int ordem[cadastros]; // vetor com valores de 0 até cadastros
    sort(cadastros, medias, ordem);

    /* Menu */
    int opcao; // deve estar definido fora da função
    do{
        printf("\n----------------------------------\n\n");
        printf("1. Mostrar dados do cadastro\n2. Mostrar alunos em ordem decrescente de notas\n3. Mostrar alunos em ordem crescente de notas\n4. Estatísticas da turma\n5. Sair\n\n");
        scanf("%d", &opcao);
        while (ch=getchar() != '\n' && ch != EOF); // limpar buffer depois de scanf
        switch(opcao){

        case 1:
            /* Display dados do cadastro +status na ordem do cadastro */
            put(cadastros, tamanhonome, nomes, tamanhonota, notas, matricula);
            break;

        case 2:
            /* Ordem decrescente de notas */
            for (i = cadastros-1; i>=0; i--){
                printf("\n----------------------------------\n\n");
                printf("Ranking: %d lugar\t\t", cadastros-i);
                printf("Número da matrícula: %d\n", matricula[ordem[i]]);
                printf("Aluno: %s\nNotas:\t", nomes[ordem[i]]);
                status(medias[i]);
                printf("\tMédia total: %.2f\n\n", medias[i]);
                for (j = 0; j<tamanhonota; j++){
                    printf("\t\tProva %d: %.2f\n", j+1, notas[ordem[i]][j]);
                }
            }
            break;

        case 3:
            /* Ordem crescente de notas */
            for (i = 0; i<cadastros; i++){
                printf("\n----------------------------------\n\n");
                printf("Ranking: %d lugar\t\t", cadastros-i);
                printf("Número da matrícula: %d\n", matricula[ordem[i]]);
                printf("Aluno: %s\nNotas:\t", nomes[ordem[i]]); // A string já contém \n
                status(medias[i]); // array medias já está ordenado
                printf("\tMédia total: %.2f\n\n", medias[i]);
                for (j = 0; j<tamanhonota; j++){
                    printf("\t\tProva %d: %.2f\n", j+1, notas[ordem[i]][j]);
                }
            }
            break;

        case 4:
            /* Estatísticas da turma */
            int menor = ordem[0]; // índice correspondente ao aluno com a menor nota
            int maior = ordem[cadastros-1]; // índice maior nota
            float mediaTurma = 0; // média das médias
            for(i = 0; i < cadastros; i++){
                mediaTurma += medias[i];
            }
            mediaTurma /= cadastros; // mediaTurma = mediaTurma / cadastros;
            
            // MAIOR NOTA
            printf("Maior nota: Aluno %s\t\tMédia %.2f\n", nomes[maior], medias[cadastros-1]);
            printf("\t\tNúmero da matrícula: %d\n", matricula[maior]);
            for(i = 0; i < 4; i++){
                printf("\t\tProva %d: %.2f\n", i, notas[maior][i]);
            }
            printf("\n");

            // MENOR NOTA
            printf("Menor nota: Aluno %s\t\tMédia %.2f\n", nomes[menor], medias[0]);
            printf("\t\tNúmero da matrícula: %d\n", matricula[menor]);
            for(i = 0; i < 4; i++){
                printf("\t\tProva %d: %.2f\n", i, notas[menor][i]);
            }
            printf("\n");

            // MÉDIA
            printf("Média da turma: %.3f\n", mediaTurma);
            break;

        case 5:
            printf("Saindo do programa! (Todos os dados serão perdidos)\n");
            break;

        default:
            printf("Opção inválida!\n");
        }
    }while(opcao != 5);

    return 0;
}


int get(int students, int namesize, char (*nomes)[namesize], int gradessize, float (*notas)[gradessize], int *matricula){
    int readsuccess, ch, i, j;

    // Loop para cadastrar alunos
    printf("\nCadastro de aluno");
    for (i = 0; i<students; i++){
        printf("\n--------------------------------------------------------------------\n");

        /* Nome */
        printf("Nome do aluno (máx. 50 caracteres, pressione ENTER para cancelar a ação): ");
        /* limpar buffer antes de fgets e strcmp (fgets acha \n deixado no
            buffer de entrada por scanf): usando while (getchar() != '\n'); */
        fgets(nomes[i], namesize, stdin);
        
        /* VERIFICAÇÃO DE VALIDADE */
        if (!strcmp(nomes[i], "\n")){ /* strcmp retorna 0 se igual,    *
                                         e 0 é falso, então negar para *
                                         verificação de equivalência   */
            return i; /*return quebra o loop*/
        }

        /* Número de Matrícula */
        printf("Número de matrícula: ");
        scanf("%d", &matricula[i]);
        while (ch=getchar() != '\n' && ch != EOF); // limpar buffer depois de scanf

        /* Notas */
        for (j = 0; j<gradessize; j++){
            printf("Nota do %d bimestre: ", j+1);
            readsuccess = scanf("%f", &notas[i][j]);
            while (ch=getchar() != '\n' && ch != EOF); // limpar buffer depois de scanf

            // verificação de leitura bem sucedida e valor válido
            if (!readsuccess || notas[i][j] < 0 || notas[i][j] > 10){
                printf("Valor inválido! Digite novamente\n");
                j--;
            }
        }
    }
    return -1; /*-1 significa que chegou ao fim do espaço disponível*/
}

int put(int students, int namesize, char (*nomes)[namesize],  int gradessize, float (*notas)[gradessize], int *matricula){
    int i, j;
    for (i = 0; i<students; i++){
        printf("\n----------------------------------\n\n");
        printf("Matrícula número %d\n", matricula[i]);
        printf("Aluno: %s\nNotas:", *(nomes + i)); // A string já contém \n
        //fputs(nomes[i], stdout); // Qualquer um funciona
        for (j = 0; j<gradessize; j++){
            printf("\t\tProva %d: %.2f\n", j+1, notas[i][j]);
        }
        // float *ptr; ptr = notas[i]; aprova(gradessize, ptr); // funciona
        med(gradessize, notas[i]); // calcula a média independentemente do array médias e chama status
    }
}

float med(int size, float *notas){
	int i;
	float avg = 0.0;
	for (i = 0; i<size; i++){
		avg = avg + notas[i];
	}
	avg /= 4;
	status(avg);
    return avg; // preciso da média do aluno fora da função
}

int status(float nota){
    if (nota>=7){
		printf("Aprovado\n");
	}
	else if (nota>=5){
		printf("Recuperação\n");
	}
	else{
		printf("Reprovado\n");
	}
}

int sort(int size, float *array, int *order){

    /* Bubble Sort                   *
        Ordena um array e um vetor   *
        ordem com a correspondência  *
        com a ordem original         */

    int ord_aux, i, j;
    float aux; // para armazenar floats temporariamente (tipo int trunca)

    for (i = 0; i<size; i++){
        order[i] = i;
    }

    for(i = 0; i<size-1; i++){
        for(j = 0; j<size-1; j++){
            if(array[j]>array[j+1]){
                aux = array[j];
                array[j] = array[j+1];
                array[j+1] = aux;
                ord_aux = order[j];
                order[j] = order[j+1];
                order[j+1] = ord_aux;
            }
        }
    }
}