#include <stdio.h>
#include <stdlib.h>

#define V 6

int grafo[V][V] = {
    {0, 1, 1, 0, 0, 0},
    {1, 0, 0, 1, 1, 0},
    {1, 0, 0, 0, 0, 1},
    {0, 1, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 1},
    {0, 0, 1, 0, 1, 0}
};

char vertices[] = {'A', 'B', 'C', 'D', 'E', 'F'};

// Estrutura para a fila (BFS)
int fila[V];
int inicio = -1, fim = -1;

void enfileirar(int v) {
    if (fim == V - 1) return;
    if (inicio == -1) inicio = 0;
    fim++;
    fila[fim] = v;
}

int desenfileirar() {
    if (inicio == -1) return -1;
    int v = fila[inicio];
    inicio++;
    if (inicio > fim) {
        inicio = fim = -1;
    }
    return v;
}

void bfs(int inicio_vertice) {
    int visitado[V] = {0};
    enfileirar(inicio_vertice);
    visitado[inicio_vertice] = 1;
    
    printf("BFS (Busca em Largura): ");
    
    while (inicio != -1) {
        int u = desenfileirar();
        printf("%c ", vertices[u]);

        for (int v = 0; v < V; v++) {
            if (grafo[u][v] == 1 && !visitado[v]) {
                visitado[v] = 1;
                enfileirar(v);
            }
        }
    }
    printf("\n");
}

void dfs(int inicio_vertice, int visitado[]) {
    visitado[inicio_vertice] = 1;
    printf("%c ", vertices[inicio_vertice]);
    
    for (int i = 0; i < V; i++) {
        if (grafo[inicio_vertice][i] == 1 && !visitado[i]) {
            dfs(i, visitado);
        }
    }
}

int main() {
    printf("Matriz de Adjacencia:\n");
    printf("  A B C D E F\n");
    for (int i = 0; i < V; i++) {
        printf("%c ", vertices[i]);
        for (int j = 0; j < V; j++) {
            printf("%d ", grafo[i][j]);
        }
        printf("\n");
    }

    printf("\n");

    // BFS
    bfs(0);

    // DFS
    int visitado[V] = {0};
    printf("DFS (Busca em Profundidade): ");
    dfs(0, visitado);
    printf("\n");

    return 0;
}