#ifndef HASH_H
#define HASH_H

#define TAM_HASH 53
#define MAX_NOME 50

typedef struct NoHash
{
    char nome[MAX_NOME + 1];
    int indice;
    struct NoHash *proximo;
} NoHash;

typedef struct
{
    NoHash *posicoes[TAM_HASH];
} TabelaHash;

void inicializarHash(TabelaHash *tabela);
unsigned int posicaoHash(const char *nome);
int buscarHash(const TabelaHash *tabela, const char *nome);

/* Recebe um nome já validado e retorna 1 se conseguir inserir. */
int inserirHash(TabelaHash *tabela, const char *nome, int indice);
void liberarHash(TabelaHash *tabela);

#endif
