#include <stdio.h>
#include <stdlib.h>

struct No {
    int dado;
    struct No *esquerda;
    struct No *direita;
    int altura;
};

int altura(struct No *no) {
    if (no == NULL)
        return 0;
    return no->altura;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

struct No* criarNo(int dado) {
    struct No* novoNo = (struct No*)malloc(sizeof(struct No));
    novoNo->dado = dado;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;
    novoNo->altura = 1;
    return novoNo;
}

struct No *rotacaoDireita(struct No *y) {
    struct No *x = y->esquerda;
    struct No *T2 = x->direita;

    x->direita = y;
    y->esquerda = T2;

    y->altura = max(altura(y->esquerda), altura(y->direita)) + 1;
    x->altura = max(altura(x->esquerda), altura(x->direita)) + 1;

    return x;
}

struct No *rotacaoEsquerda(struct No *x) {
    struct No *y = x->direita;
    struct No *T2 = y->esquerda;

    y->esquerda = x;
    x->direita = T2;

    x->altura = max(altura(x->esquerda), altura(x->direita)) + 1;
    y->altura = max(altura(y->esquerda), altura(y->direita)) + 1;

    return y;
}

int fatorBalanceamento(struct No *no) {
    if (no == NULL)
        return 0;
    return altura(no->esquerda) - altura(no->direita);
}

struct No* inserir(struct No* no, int dado) {
    if (no == NULL)
        return criarNo(dado);

    if (dado < no->dado)
        no->esquerda = inserir(no->esquerda, dado);
    else if (dado > no->dado)
        no->direita = inserir(no->direita, dado);
    else
        return no;

    no->altura = 1 + max(altura(no->esquerda), altura(no->direita));

    int balance = fatorBalanceamento(no);

    if (balance > 1 && dado < no->esquerda->dado)
        return rotacaoDireita(no);

    if (balance < -1 && dado > no->direita->dado)
        return rotacaoEsquerda(no);

    if (balance > 1 && dado > no->esquerda->dado) {
        no->esquerda = rotacaoEsquerda(no->esquerda);
        return rotacaoDireita(no);
    }

    if (balance < -1 && dado < no->direita->dado) {
        no->direita = rotacaoDireita(no->direita);
        return rotacaoEsquerda(no);
    }

    return no;
}

void preOrdem(struct No* no) {
    if (no != NULL) {
        printf("%d ", no->dado);
        preOrdem(no->esquerda);
        preOrdem(no->direita);
    }
}

int main() {
    struct No *raiz = NULL;

    printf("Inserindo 10...\n");
    raiz = inserir(raiz, 10);
    printf("Inserindo 20...\n");
    raiz = inserir(raiz, 20);
    printf("Rotação Esquerda, raiz agora eh 20.\n");
    printf("Inserindo 30...\n");
    raiz = inserir(raiz, 30);
    printf("Rotação Esquerda, raiz agora eh 20.\n");
    
    printf("Arvore apos insercao de 10, 20, 30 (Pre-ordem): ");
    preOrdem(raiz);
    printf("\n");

    printf("Inserindo 40...\n");
    raiz = inserir(raiz, 40);
    printf("Inserindo 50...\n");
    raiz = inserir(raiz, 50);
    
    printf("Arvore apos insercao de 10,20,30,40,50 (Pre-ordem): ");
    preOrdem(raiz);
    printf("\n");
    
    printf("Inserindo 25...\n");
    printf("Rotacao Dupla (Esquerda-Direita) no no 30.\n");
    raiz = inserir(raiz, 25);
    
    printf("Arvore final apos todas as insercoes (Pre-ordem): ");
    preOrdem(raiz);
    printf("\n");
    
    return 0;
}