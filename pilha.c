#include <stdio.h>
#include <stdlib.h>

//declaração da estrutura do no

struct no {
    int numero;
    struct no *proximo;
};

//fução que insere um no na pilha

struct no *push(struct no *cabeca, int numero) {
    struct no *novoNo = (struct no *) malloc(sizeof(struct no));
    novoNo -> numero = numero;
    novoNo -> proximo = cabeca;

    return novoNo;
}

//função que remove no da pilha

struct no *pop(struct no *cabeca) {
    //caso muito facil: lista vazia
    if (cabeca == NULL) {
        return cabeca;
    }

    //caso medio facil: lista não vazia
    struct no *excluir = cabeca;
    cabeca = cabeca -> proximo;
    printf("%d\n", excluir -> numero);
    free(excluir);

    return cabeca;
}

//função principal do programa

int main(){
    struct no *pilha = NULL;
    int i;

    for (i = 0; i < 100000000; i++){
        pilha = push(pilha, i);
    }

    for (i = 0; i < 10; i++){
        pilha = pop(pilha);
    }

    return 0;
}