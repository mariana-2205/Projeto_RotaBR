#include <stdlib.h>
#include <string.h>

#include "hash.h"

static unsigned int djb2(const char *nome)
{
    unsigned int h = 5381;

    while (*nome != '\0') {
        h = h * 33 + (unsigned char)*nome;
        nome++;
    }
    return h;
}

unsigned int posicaoHash(const char *nome)
{
    return djb2(nome) % TAM_HASH;
}

void inicializarHash(TabelaHash *tabela)
{
    for (int i = 0; i < TAM_HASH; i++) {
        tabela->posicoes[i] = NULL;
    }
}

int buscarHash(const TabelaHash *tabela, const char *nome)
{
    unsigned int posicao = posicaoHash(nome);
    const NoHash *atual = tabela->posicoes[posicao];

    while (atual != NULL) {
        if (strcmp(atual->nome, nome) == 0) {
            return atual->indice;
        }
        atual = atual->proximo;
    }
    return -1;
}

int inserirHash(TabelaHash *tabela, const char *nome, int indice)
{
    unsigned int posicao = posicaoHash(nome);
    NoHash *novo = malloc(sizeof *novo);

    if (novo == NULL) {
        return 0;
    }

    strcpy(novo->nome, nome);
    novo->indice = indice;

    /* As cidades que caem na mesma posição ficam na mesma lista. */
    novo->proximo = tabela->posicoes[posicao];
    tabela->posicoes[posicao] = novo;
    return 1;
}

void liberarHash(TabelaHash *tabela)
{
    for (int i = 0; i < TAM_HASH; i++) {
        while (tabela->posicoes[i] != NULL) {
            NoHash *atual = tabela->posicoes[i];
            tabela->posicoes[i] = atual->proximo;
            free(atual);
        }
    }
}
