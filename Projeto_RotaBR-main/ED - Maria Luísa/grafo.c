#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "fila.h"
#include "grafo.h"

void inicializarGrafo(Grafo *grafo)
{
    grafo->qtdCidades = 0;
    memset(grafo->estradas, 0, sizeof grafo->estradas);
    inicializarHash(&grafo->hash);
}

void liberarGrafo(Grafo *grafo)
{
    liberarHash(&grafo->hash);
    inicializarGrafo(grafo);
}

int buscarCidade(const Grafo *grafo, const char *nome)
{
    return buscarHash(&grafo->hash, nome);
}

void comandoCidade(Grafo *grafo, const char *nome)
{
    if (nome[0] == '\0' || strlen(nome) > MAX_NOME) {
        printf("ERRO: nome de cidade invalido\n");
        return;
    }

    if (buscarCidade(grafo, nome) != -1) {
        printf("ERRO: cidade %s ja cadastrada\n", nome);
        return;
    }

    if (grafo->qtdCidades == MAX_CIDADES) {
        printf("ERRO: limite de %d cidades atingido\n", MAX_CIDADES);
        return;
    }

    int indice = grafo->qtdCidades;
    if (!inserirHash(&grafo->hash, nome, indice)) {
        printf("ERRO: memoria insuficiente\n");
        return;
    }

    strcpy(grafo->nomes[indice], nome);
    grafo->qtdCidades++;
}

void comandoHash(const Grafo *grafo, const char *nome)
{
    printf("> HASH %s\n", nome);

    if (buscarCidade(grafo, nome) == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome);
        return;
    }

    printf("%s -> posicao %u\n", nome, posicaoHash(nome));
}

static void dijkstra(const Grafo *grafo, int origem, int destino)
{
    long long distancias[MAX_CIDADES];
    int anteriores[MAX_CIDADES];
    int visitadas[MAX_CIDADES] = {0};
    int caminho[MAX_CIDADES];
    int tamanhoCaminho = 0;

    /* Uma distância de -1 indica que a cidade ainda não foi alcançada. */
    for (int i = 0; i < grafo->qtdCidades; i++) {
        distancias[i] = -1;
        anteriores[i] = -1;
    }
    distancias[origem] = 0;

    for (int i = 0; i < grafo->qtdCidades; i++) {
        int atual = -1;

        /* Escolhe a cidade não visitada com a menor distância conhecida. */
        for (int j = 0; j < grafo->qtdCidades; j++) {
            if (!visitadas[j] && distancias[j] >= 0 &&
                (atual == -1 || distancias[j] < distancias[atual])) {
                atual = j;
            }
        }

        if (atual == -1 || atual == destino) {
            break;
        }
        visitadas[atual] = 1;

        for (int vizinha = 0; vizinha < grafo->qtdCidades; vizinha++) {
            int km = grafo->estradas[atual][vizinha];

            if (km > 0 && !visitadas[vizinha]) {
                long long novaDistancia = distancias[atual] + km;

                if (distancias[vizinha] == -1 || novaDistancia < distancias[vizinha]) {
                    distancias[vizinha] = novaDistancia;
                    anteriores[vizinha] = atual;
                }
            }
        }
    }

    if (distancias[destino] == -1) {
        printf("SEM ROTA\n");
        return;
    }

    /* O vetor de anteriores permite voltar do destino até a origem. */
    for (int cidade = destino; cidade != -1; cidade = anteriores[cidade]) {
        caminho[tamanhoCaminho] = cidade;
        tamanhoCaminho++;
    }

    for (int i = tamanhoCaminho - 1; i >= 0; i--) {
        printf("%s", grafo->nomes[caminho[i]]);
        if (i > 0) {
            printf(" -> ");
        }
    }
    printf(" (%lld km)\n", distancias[destino]);
}

void comandoRota(const Grafo *grafo, const char *origem, const char *destino)
{
    printf("> ROTA %s %s\n", origem, destino);

    int inicio = buscarCidade(grafo, origem);
    if (inicio == -1) {
        printf("ERRO: cidade %s nao encontrada\n", origem);
        return;
    }

    int fim = buscarCidade(grafo, destino);
    if (fim == -1) {
        printf("ERRO: cidade %s nao encontrada\n", destino);
        return;
    }

    dijkstra(grafo, inicio, fim);
}

// Ordena as cidades em ordem alfabética
void ordenar_cidades(const Grafo *grafo, int v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            // Compara os nomes das cidades e troca se estiverem fora de ordem
            if (strcmp(grafo->nomes[v[j]], grafo->nomes[v[j + 1]]) > 0) {
                int temp = v[j];
                v[j] = v[j + 1];
                v[j + 1] = temp;
            }
        }
    }
}

// Cadastra uma estrada de mão dupla
void comandoEstrada(Grafo *grafo, const char *a, const char *b, int distancia){
    int u = buscarCidade(grafo, a);
    int v = buscarCidade(grafo, b);

    // Verifica se as cidades existem
    if (u == -1) {
        printf("ERRO: cidade %s nao encontrada\n", a);
        return;
    }
    if (v == -1) {
        printf("ERRO: cidade %s nao encontrada\n", b);
        return;
    }

    // Adiciona a estrada no grafo (mão dupla)
    grafo->estradas[u][v] = distancia;
    grafo->estradas[v][u] = distancia;
}

// Lista as cidades ligadas à cidade especificada e a distância até elas
void comandoVizinhos(const Grafo *grafo, const char *nome){
    printf("> VIZINHOS %s\n", nome);
    
    int a = buscarCidade(grafo, nome);

    // Verifica se a cidade existe
    if (a == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome);
        return;
    }

    // Cria um vetor para armazenar os vizinhos e a quantidade de vizinhos encontrados
    int vizinhos[MAX_CIDADES];
    int qtd = 0;

    // Percorre todas as cidades e verifica se há estrada entre a cidade a e a cidade b
    for (int b = 0; b < grafo->qtdCidades; b++) {
        if (grafo->estradas[a][b] > 0) { // Se houver estrada, adiciona a cidade b à lista de vizinhos
            vizinhos[qtd] = b;
            qtd++;
        }
    }

    ordenar_cidades(grafo, vizinhos, qtd); // Ordena os vizinhos em ordem alfabética

    // Imprime os vizinhos e a distância até eles
    for (int i = 0; i < qtd; i++) {
        printf("%s %d\n", grafo->nomes[vizinhos[i]], grafo->estradas[a][vizinhos[i]]);
    }
}

// Todas as cidades que dá para alcancar saindo de a
void comandoAlcance(const Grafo *grafo, const char *nome){
    printf("> ALCANCE %s\n", nome);
    
    // Verifica se a cidade existe
    int origem = buscarCidade(grafo, nome);
    if (origem == -1) {
        printf("ERRO: cidade %s nao encontrada\n", nome);
        return;
    }

    int visitadas[MAX_CIDADES] = {0}; // Marca as cidades visitadas
    int lista[MAX_CIDADES]; // Lista das cidades alcançadas
    int qtd = 0; // Quantidade de cidades alcançadas
    Fila f;

    // Inicializa a fila e marca a cidade de origem como visitada
    fila_inicializar(&f);
    visitadas[origem] = 1;
    enfileirar(&f, origem);

    // Percorre todas as cidades alcançadas usando busca em largura (BFS)
    while (!fila_vazia(&f)) {
        int atual = desenfileirar(&f);

        // Adiciona a cidade atual à lista de cidades alcançadas
        for (int i = 0; i < grafo->qtdCidades; i++) {
            if (grafo->estradas[atual][i] > 0 && !visitadas[i]) { // Se houver estrada e a cidade ainda não foi visitada
                visitadas[i] = 1; // Marca a cidade como visitada
                enfileirar(&f, i); // Adiciona a cidade à fila para visitar seus vizinhos
                lista[qtd] = i; // Adiciona a cidade à lista de cidades alcançadas
                qtd++; // Incrementa a quantidade de cidades alcançadas
            }
        }
    }

    ordenar_cidades(grafo, lista, qtd); // Ordena a lista de cidades alcançadas em ordem alfabética

    // Imprime a lista de cidades alcançadas
    for (int i = 0; i < qtd; i++) {
        printf("%s ", grafo->nomes[lista[i]]);
    }
    printf("\n");
}

// Função para realizar a busca em profundidade (DFS) e marcar as cidades visitadas
void dfs(const Grafo *grafo, int u, int visitado[], int regiao[], int *qtd) {
    // Marca a cidade atual como visitada e adiciona à região
    visitado[u] = 1;
    regiao[*qtd] = u;
    (*qtd)++;

    // Percorre todas as cidades vizinhas da cidade atual
    for (int i = 0; i < grafo->qtdCidades; i++) {
        if (grafo->estradas[u][i] > 0 && !visitado[i]) { // Se houver estrada e a cidade vizinha ainda não foi visitada
            dfs(grafo, i, visitado, regiao, qtd); // Recursão para visitar a cidade vizinha
        }
    }
}

// Quantidade de regiões isoladas e as cidades de cada uma
void comandoRegioes(const Grafo *grafo) {
    printf("> REGIOES\n");

    int visitado[MAX_CIDADES] = {0}; // Marca as cidades visitadas
    int regioes[MAX_CIDADES][MAX_CIDADES]; // Armazena as cidades de cada região
    int tam_regiao[MAX_CIDADES]; // Armazena o tamanho de cada região
    int qtd_regioes = 0; // Quantidade de regiões encontradas

    // Percorre todas as cidades do grafo e realiza a busca em profundidade (DFS) para encontrar regiões isoladas
    for (int i = 0; i < grafo->qtdCidades; i++) {
        if (!visitado[i]) { // Se a cidade ainda não foi visitada, inicia uma nova região
            tam_regiao[qtd_regioes] = 0;

            // Realiza a busca em profundidade (DFS) para marcar todas as cidades da região
            dfs(grafo, i, visitado, regioes[qtd_regioes], &tam_regiao[qtd_regioes]);
            
            ordenar_cidades(grafo, regioes[qtd_regioes], tam_regiao[qtd_regioes]); // Ordena as cidades da região em ordem alfabética
            
            qtd_regioes++; // Incrementa a quantidade de regiões encontradas
        }
    }

    // Ordena as regiões em ordem alfabética com base no nome da primeira cidade de cada região
    for(int i = 0; i < qtd_regioes; i++) {
        for (int j = 0; j < qtd_regioes - 1 - i; j++) { // Bubble sort para ordenar as regiões
            int primeiraA = regioes[j][0];
            int primeiraB = regioes[j + 1][0];

            // Compara os nomes das primeiras cidades das regiões e troca se estiverem fora de ordem
            if (strcmp(grafo->nomes[primeiraA], grafo->nomes[primeiraB]) > 0) {
                int aux_tam = tam_regiao[j];
                tam_regiao[j] = tam_regiao[j + 1];
                tam_regiao[j + 1] = aux_tam;

                // Troca as cidades das regiões
                int aux_Vet[MAX_CIDADES];
                memcpy(aux_Vet, regioes[j], sizeof(aux_Vet));
                memcpy(regioes[j], regioes[j + 1], sizeof(aux_Vet));
                memcpy(regioes[j + 1], aux_Vet, sizeof(aux_Vet)); 
            }
        }
    }

    // Imprime a quantidade de regiões e as cidades de cada região
    printf("%d regioes\n", qtd_regioes);

    for (int i = 0; i < qtd_regioes; i++) {
        printf("Regiao %d:", i + 1);

        for (int j = 0; j < tam_regiao[i]; j++) {
            printf(" %s", grafo->nomes[regioes[i][j]]);
        }
        printf("\n");
    }
}
