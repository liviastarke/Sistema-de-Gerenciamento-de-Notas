#include <stdio.h>

unsigned long long fatorial(unsigned long long n){
	if (n == 0){
		return 1;
	}

	for(unsigned long long i = n-1; i > 1; i--){
		n *= i;
	}
	return n;
}

int main(){
	// Triângulo de Pascal
	// Pode ser calculado também usando recursividade, mas não necessariamente
	int max; // max = 5;
	//int aux = 1, aux2 = 1;
	int cont = 0;
	printf("Digite o número de linhas do Triângulo de Pascal (máximo 21): ");
	scanf("%d", &max);

	for(int i = 0; i < max; i++){
		for(int j = 0; j <= i; j++){
			printf("%llu ", (unsigned long long)(fatorial(i)/(fatorial(j)*fatorial(i-j))));
		}
		printf("\n");
	}
}
