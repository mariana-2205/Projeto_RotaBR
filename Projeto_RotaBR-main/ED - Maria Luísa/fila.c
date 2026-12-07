#include "fila.h"

// Inicializa a fila
void fila_inicializar(Fila *fila){
    fila->inicio = 0;
    fila->fim = 0;
}

// Retorna 1 se a fila estiver vazia, 0 caso contrário
int fila_vazia(const Fila *fila){
    return fila->fim == fila->inicio;
}

void enfileirar(Fila *fila, int valor){
    fila->itens[fila->fim] = valor; // Armazena o valor no fim da fila
    fila->fim++; // Move o fim da fila para a próxima posição
}

int desenfileirar(Fila *fila){
    int valor = fila->itens[fila->inicio]; // Armazena o valor do início da fila
    fila->inicio++; // Move o início da fila para o próximo elemento
    return valor;
}