#ifndef GRAFO_H
#define GRAFO_H

#include "hash.h"

#define MAX_CIDADES 50

typedef struct {
    int qtdCidades;
    char nomes[MAX_CIDADES][MAX_NOME + 1];

    /* A posição [a][b] guarda a distância em km, ou 0 se não há estrada. */
    int estradas[MAX_CIDADES][MAX_CIDADES];
    TabelaHash hash;
} Grafo;

void inicializarGrafo(Grafo *grafo);
void liberarGrafo(Grafo *grafo);

/* Procura o nome na hash e devolve o índice ou -1. */
int buscarCidade(const Grafo *grafo, const char *nome);

// Funções de comando
void comandoCidade(Grafo *grafo, const char *nome);

void comandoHash(const Grafo *grafo, const char *nome);

void comandoRota(const Grafo *grafo, const char *origem, const char *destino);

void comandoEstrada(Grafo *grafo, const char *a, const char *b, int distancia);

void comandoVizinhos(const Grafo *grafo, const char *nome);

void comandoAlcance(const Grafo *grafo, const char *nome);

void comandoRegioes(const Grafo *grafo);

#endif
