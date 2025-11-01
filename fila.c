#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

struct no {
    int numero;
    struct no *proximo;
};

struct deque {
    struct no *filaNormal;
    struct no *filaPreferencial;
};

//função que insere um no no deque

struct deque *entrar(struct deque *cabeca, bool tipo, int numero) {
    //alocação de memoria do novo no
    struct no *novoNo = (struct no *) malloc(sizeof(struct no));
    novoNo -> numero = numero;
    novoNo -> proximo = NULL;

    //inserção na fila propriamente dito
    if (tipo) { // fila normal
        novoNo -> proximo = cabeca -> filaNormal;
        cabeca -> filaNormal = novoNo;
    } else { //fila preferencial
        novoNo -> proximo = cabeca -> filaPreferencial;
        cabeca -> filaPreferencial = novoNo;
    }

    return cabeca;
}

//função que remove um no da fila

struct no *sair(struct no *fila) {
    //lista vazia
    if (fila == NULL) {
        return NULL;
    }

    //caso medio facil: fila so tem um unico no
    if(fila -> proximo == NULL) {
        printf("%d\n", fila -> numero);
        free(fila);
        return NULL;
    }

    //caso dificil: fila tem mais de um no, percorrer até o penultimo
    struct no *penultimo = fila;
    while (penultimo -> proximo -> proximo != NULL) {
        penultimo = penultimo -> proximo;
    }
    printf("%d\n", penultimo -> proximo -> numero);
    free(penultimo -> proximo);
    penultimo -> proximo = NULL;
    return fila;
}

//função que gera o atendimento do deque

void atender(struct deque *cabeca, int *contador) {
    //caso muito facil: deque vazio
    if((cabeca -> filaNormal == NULL) && (cabeca -> filaPreferencial == NULL)) {
        return;
    }

    // caso facil: so tem normal
    if (cabeca -> filaPreferencial == NULL) {
        cabeca -> filaNormal = sair(cabeca -> filaNormal);
        return;
    }

    //caso facil: so tem preferencial
    if (cabeca -> filaNormal == NULL) {
        cabeca -> filaPreferencial = sair(cabeca -> filaPreferencial);
        return;
    }

    //caso dificil: tem atendimento nas duas filas
    if (*contador > 4) {
        cabeca -> filaNormal = sair(cabeca -> filaNormal);
        *contador = 0;
    } else {
        cabeca -> filaPreferencial = sair(cabeca -> filaPreferencial);
        (*contador)++;
    }
}

//função principal do programa

int main(){
    struct deque *cabeca = (struct deque *) malloc(sizeof(struct deque));
    cabeca -> filaNormal = NULL;
    cabeca -> filaPreferencial = NULL;
    int i;
    int contador = 0;

    for (i=0 ; i<100 ; i++) {
        cabeca = entrar(cabeca, false, i);
    }
        for (i=100 ; i<110 ; i++) {
        cabeca = entrar(cabeca, true, i);
    }
    for (i=0 ; i<100 ; i++) {
        atender(cabeca, &contador);
    }
}