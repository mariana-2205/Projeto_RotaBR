#include <stdio.h>
#include <string.h>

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
