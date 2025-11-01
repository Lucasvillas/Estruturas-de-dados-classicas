//programa que implementa um grafo

#include <stdio.h>

//declaração de constantes

#define TAMANHO 5

//função que constroi o grafos

void construir(int grafo[TAMANHO][TAMANHO]) {
    int i,j,adjacencia;

    //inicialização da memoria
    for(i = 0 ; i < TAMANHO ; i++) {
        for(j = 0 ; j < TAMANHO ; j++) {
            grafo[i][j] = 0;
        }
    }

    //construção propriamente dita

    for(i = 0 ; i < (TAMANHO-1) ; i++) {
        for(j = (i+1) ; j < TAMANHO ; j++) {
            printf("Digete <1> se %d for adjacente a %d: ", i,j);
            scanf("%d", &adjacencia);
            grafo[i][j] = adjacencia;
            grafo[j][i] = adjacencia;
        }
    }
}

//função que imprime o grafo

void imprimir(int grafo[TAMANHO][TAMANHO]) {
    int i,j;

    printf("==============================\n");
    printf("Vertice\t\tVizinhanca\n");
    for(i = 0 ; i < TAMANHO ; i++) {
        printf("%d\t\t", i);
        for(j = 0 ; j < TAMANHO ; j++) {
            if (grafo[i][j]) {
                printf("%d, ", j);
            }
        }
        printf("\n");
    }
    printf("==============================\n");
}

//função que descobre o vertice mais popular

void descobrirMaiorGrau(int grafo[TAMANHO][TAMANHO]) {
    int i, j, vertice, maiorGrau, contador;

    maiorGrau = 0;
    for(i = 0 ; i < (TAMANHO) ; i++) {
        contador = 0;
        for(j = 0 ; j < TAMANHO ; j++) {
            if(grafo[i][j]) {
                contador++;
            }
        }
        if(contador > maiorGrau){
            vertice = i;
            maiorGrau = contador;
        }
    }
    printf("O vertice mais popular e: %d\n", vertice);
}

//função principal de execução do programa

int main() {
    int grafo[TAMANHO][TAMANHO];

    construir(grafo);
    imprimir(grafo);
    descobrirMaiorGrau(grafo);
    printf("------------------------------");
}