#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

struct No {
    int dado;
    struct No *esquerda;
    struct No *direita;
    int altura;
};

// Protótipos de função
int altura(struct No *no);
int max(int a, int b);
struct No* criarNo(int dado);
struct No *rotacaoDireita(struct No *y);
struct No *rotacaoEsquerda(struct No *x);
int fatorBalanceamento(struct No *no);
struct No* inserir(struct No* no, int dado);
int esta_balanceada(struct No *no);
void preOrdem(struct No* no);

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

int esta_balanceada(struct No *no) {
    if (no == NULL) {
        return 1;
    }
    int balance = fatorBalanceamento(no);
    if (balance > 1 || balance < -1) {
        return 0;
    }
    return esta_balanceada(no->esquerda) && esta_balanceada(no->direita);
}

void preOrdem(struct No* no) {
    if (no != NULL) {
        printf("%d ", no->dado);
        preOrdem(no->esquerda);
        preOrdem(no->direita);
    }
}

int main() {
    struct No *raizAVL = NULL;

    raizAVL = inserir(raizAVL, 10);
    raizAVL = inserir(raizAVL, 20);
    raizAVL = inserir(raizAVL, 30);
    raizAVL = inserir(raizAVL, 40);
    raizAVL = inserir(raizAVL, 50);

    printf("Arvore AVL apos insercoes. Esta balanceada? %s\n", esta_balanceada(raizAVL) ? "Sim" : "Nao");
    printf("Percurso Pre-ordem: ");
    preOrdem(raizAVL);
    printf("\n");
    
    struct No *raizNaoAVL = criarNo(50);
    raizNaoAVL->esquerda = criarNo(30);
    raizNaoAVL->esquerda->esquerda = criarNo(20);
    
    printf("Arvore NAO-AVL. Esta balanceada? %s\n", esta_balanceada(raizNaoAVL) ? "Sim" : "Nao");
    
    return 0;
}