#ifndef FILA_H
#define FILA_H

#include "grafo.h"

// Dados
typedef struct {
    int itens[MAX_CIDADES];
    int inicio, fim;
} Fila;

// Funções
void fila_inicializar(Fila *fila);
int fila_vazia(const Fila *fila);
void enfileirar(Fila *fila, int valor);
int desenfileirar(Fila *fila);

#endif