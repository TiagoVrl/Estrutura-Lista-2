#include <stdio.h>
#include <stdlib.h>

// Estrutura do nó
struct No {
    int dado;
    struct No *esquerda;
    struct No *direita;
};

// Funções de construção e percurso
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

void preOrdem(struct No* no) {
    if (no != NULL) {
        printf("%d ", no->dado);
        preOrdem(no->esquerda);
        preOrdem(no->direita);
    }
}

void inOrdem(struct No* no) {
    if (no != NULL) {
        inOrdem(no->esquerda);
        printf("%d ", no->dado);
        inOrdem(no->direita);
    }
}

void posOrdem(struct No* no) {
    if (no != NULL) {
        posOrdem(no->esquerda);
        posOrdem(no->direita);
        printf("%d ", no->dado);
    }
}

// Função principal para teste
int main() {
    struct No* raiz = NULL;
    int valores[] = {10, 4, 15, 2, 6, 12, 18};
    int i;
    int n = sizeof(valores) / sizeof(valores[0]);

    for (i = 0; i < n; i++) {
        raiz = inserirNo(raiz, valores[i]);
    }

    printf("Percurso Pre-ordem: ");
    preOrdem(raiz);
    printf("\n");

    printf("Percurso Em-ordem: ");
    inOrdem(raiz);
    printf("\n");

    printf("Percurso Pos-ordem: ");
    posOrdem(raiz);
    printf("\n");

    return 0;
}