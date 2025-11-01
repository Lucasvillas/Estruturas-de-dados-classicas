//programa que implementa uma lista de encadeamento circular

#include <stdio.h>
#include <stdlib.h>

//declaracao da estrutura do no

struct no {
    int numero;
    struct no *proximo;
};

//Funcao que insere um no na lista

struct no *inserir(struct no *cabeca, int numero) {
    //alocacao de novo no
    struct no *novoNo = (struct no *) malloc(sizeof(struct no));
    novoNo -> numero = numero;
    novoNo -> proximo = NULL;

    //caso facil: lista vazia
    if(cabeca == NULL) {
        novoNo -> proximo = novoNo;
        return novoNo;
    }

    //caso dificil: lista não vazia (inserção no final)
    struct no *ultimo = cabeca;
    while(ultimo -> proximo != cabeca) {
        ultimo = ultimo -> proximo;
    }
    ultimo -> proximo = novoNo;
    novoNo -> proximo = cabeca;

    return cabeca;


}

//funcao que remove um no da lista

struct no *remover(struct no *cabeca, int numero) {
    //caso muito facil: lista vazia
    if (cabeca == NULL){
        return NULL;
    }

    //caso 2 e 3 dificil: remover o primeiro ou o unico
    if (cabeca -> numero == numero) {
        if (cabeca == cabeca -> proximo) { // caso 3 remover o unico
            free(cabeca);
            return NULL;
        } else { //caso 2 remover o primeiro que nao seja unico
            struct no *ultimo = cabeca;
            while (ultimo -> proximo != cabeca) {
                ultimo = ultimo -> proximo;
            }
            struct no *excluir = cabeca;
            cabeca = cabeca -> proximo;
            ultimo -> proximo = cabeca;
            free(excluir);

            return cabeca;
        }
    }

    //caso (4, 5, 6) muito dificil: remover no meio ou no final
    struct no *ponteiro = cabeca;
    while ((ponteiro -> proximo != cabeca) && // procurei essa porra e não achei
       (ponteiro -> proximo -> numero != numero)) { //parei exatamente na posição anterior do no que eu quero excluir nessa porra
        ponteiro = ponteiro -> proximo;
    }
    if (ponteiro -> proximo == cabeca) { // caso (6) não achei
        return cabeca;
    }
    //caso (4 e 5)excluir no meio ou no final
    struct no *excluir = ponteiro -> proximo;
    ponteiro -> proximo = ponteiro -> proximo -> proximo;
    free(excluir);

    return cabeca;
}

//funcao que imprime a lista na tela
void imprimir(struct no *cabeca) {
    //caso facil: lista vazia
    if (cabeca == NULL) {
        return;
    }

    //caso dificil: tem pelo menos 1 no
    struct no *ponteiro = cabeca;
    do {
        printf("%d\n", ponteiro -> numero);
        ponteiro = ponteiro -> proximo;
    } while (ponteiro != cabeca);
}

//funcao que constroi um menu na tela
int menu(){
    int opcao = 0;

    printf("+----------------+\n");
    printf("| Menu De Opcoes |\n");
    printf("+----------------+\n");
    printf("| 1 - Inserir    |\n");
    printf("| 2 - Remover    |\n");
    printf("| 3 - Imprimir   |\n");
    printf("| 4 - Sair       |\n");
    printf("+----------------+\n");
    printf("Digite a sua opcao: ");
    scanf("%d", &opcao);

    return opcao;
}

int main(){
    struct no *cabeca = NULL;
    int opcao = 0;
    int numero = 0;

    while (opcao != 4) {
        opcao = menu();

        switch (opcao){
        case 1:
            printf("Digite o numero a inserir: ");
            scanf("%d", &numero);
            cabeca = inserir(cabeca, numero);
            break;
        case 2:
            printf("Digite um numero: ");
            scanf("%d", &numero);
            cabeca = remover(cabeca, numero);
            break;
        case 3:
            imprimir(cabeca);
            break;
        }
    }
}