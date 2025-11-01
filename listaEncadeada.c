#include <stdio.h>
#include <stdlib.h>

//declaracao da estrutura do no
struct no{
    int numero;
    struct no *anterior;
    struct no *proximo;
};

//funcao que insere um no na lista
struct no *inserir(struct no *cabeca, int numero){
    //alocacao de novo no
    struct no *novoNo = (struct no *) malloc(sizeof(struct no));
    novoNo -> numero = numero;
    novoNo -> anterior = NULL;
    novoNo -> proximo = NULL;

    //caso facil: lista vazia
    if(cabeca == NULL){
        cabeca = novoNo;
        return cabeca;
    }

    //caso dificil: lista NAO vazia
    struct no *ultimo = cabeca;
    while (ultimo -> proximo != NULL) {
        ultimo = ultimo -> proximo;
    }
    ultimo -> proximo = novoNo;
    novoNo -> anterior = ultimo;

    return cabeca;
}

//funcao que remove um no da lista
struct no *remover(struct no *cabeca, int numero) {
    //cenario muito facil: lista vazia
    if (cabeca == NULL) {
        return NULL;
    }
    //cenario facil: excluir o primeiro
    if (cabeca -> numero == numero) {
        struct no *excluir = cabeca;
        cabeca = cabeca -> proximo;
        if (cabeca != NULL) {
            cabeca -> anterior = NULL;
        }
        free(excluir);

        return cabeca;
    }

    //cenario dificil: excluir no meio ou no fim
    struct no *ponteiro = cabeca;
    while((ponteiro != NULL) && (ponteiro -> numero != numero)) {
        ponteiro = ponteiro -> proximo;
    }
    if (ponteiro == NULL){
        return cabeca;
    }
    ponteiro -> anterior -> proximo = ponteiro -> proximo;
    if (ponteiro -> proximo != NULL) {
        //cenario de exclusao do ultimo
        ponteiro -> proximo -> anterior = ponteiro -> anterior;
    }

    free(ponteiro);

    return cabeca;
}

//funcao que imprime os nos da lista
void imprimir (struct no *cabeca){
    struct no *ponteiro = cabeca;

    while (ponteiro != NULL) {
        printf("%d, ", ponteiro -> numero);
        ponteiro = ponteiro -> proximo;
    }
    printf("\n");
}

// funcao que modela um menu de opcoes
int menu() {
    int opcao;

    printf("+----------------+\n");
    printf("| Menu de Opcoes |\n");
    printf("+----------------+\n");
    printf("| 1 - Inserir    |\n");
    printf("| 2 - Remover    |\n");
    printf("| 3 - Imprimir   |\n");
    printf("| 4 - sair       |\n");
    printf("+----------------+\n");
    printf("Digite a opcao: ");
    scanf("%d", &opcao);

    return opcao;
}

// funcao principal de execucao de programa
int main() {

    struct no *cabeca = NULL;
    int opcao = 0;
    int numero = 0;

    while (opcao != 4) {
        opcao = menu();

        switch(opcao) {
        case 1:
            printf("Digite o numero: ");
            scanf("%d", &numero);
            cabeca = inserir(cabeca, numero);
            break;
        case 2:
            printf("Digite o numero: ");
            scanf("%d", &numero);
            cabeca = remover(cabeca, numero);
            break;
        case 3:
            imprimir(cabeca);
            break;
        }
    }
}