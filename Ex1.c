#include <stdio.h>
#include <stdlib.h>

// Estrutura do nó
struct No {
    int dado;
    struct No *esquerda;
    struct No *direita;
};

// Funções de construção e remoção
struct No* criarNo(int dado) {
    struct No* novoNo = (struct No*)malloc(sizeof(struct No));
    novoNo->dado = dado;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    return novoNo;
}

struct No* inserirNo(struct No* raiz, int dado) {
    if (raiz == NULL) {
        return criarNo(dado);
    }
    if (dado < raiz->dado) {
        raiz->esquerda = inserirNo(raiz->esquerda, dado);
    } else if (dado > raiz->dado) {
        raiz->direita = inserirNo(raiz->direita, dado);
    }
    return raiz;
}

struct No* menorValorNo(struct No* no) {
    struct No* atual = no;
    while (atual && atual->esquerda != NULL) {
        atual = atual->esquerda;
    }
    return atual;
}

struct No* removerNo(struct No* raiz, int dado) {
    if (raiz == NULL) {
        return raiz;
    }
    if (dado < raiz->dado) {
        raiz->esquerda = removerNo(raiz->esquerda, dado);
    } else if (dado > raiz->dado) {
        raiz->direita = removerNo(raiz->direita, dado);
    } else {
        if (raiz->esquerda == NULL) {
            struct No* temp = raiz->direita;
            free(raiz);
            return temp;
        } else if (raiz->direita == NULL) {
            struct No* temp = raiz->esquerda;
            free(raiz);
            return temp;
        }
        struct No* temp = menorValorNo(raiz->direita);
        raiz->dado = temp->dado;
        raiz->direita = removerNo(raiz->direita, temp->dado);
    }
    return raiz;
}

void inOrdem(struct No* no) {
    if (no != NULL) {
        inOrdem(no->esquerda);
        printf("%d ", no->dado);
        inOrdem(no->direita);
    }
}

// Função principal para teste
int main() {
    struct No* raiz = NULL;
    int valores[] = {45, 20, 60, 15, 25, 50, 70, 65, 80};
    int i;
    int n = sizeof(valores) / sizeof(valores[0]);

    for (i = 0; i < n; i++) {
        raiz = inserirNo(raiz, valores[i]);
    }

    printf("Arvore antes da remocao (In-ordem): ");
    inOrdem(raiz);
    printf("\n");

    raiz = removerNo(raiz, 60);

    printf("Arvore apos a remocao do no 60 (In-ordem): ");
    inOrdem(raiz);
    printf("\n");

    return 0;
}