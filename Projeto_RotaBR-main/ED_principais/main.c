#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "grafo.h"

#define TAM_LINHA 256

int main(){
    Grafo grafo;
    inicializarGrafo(&grafo);

    char linha[TAM_LINHA];
    char comando[32];
    char origem[MAX_NOME + 1];
    char destino[MAX_NOME + 1];
    int distancia;

    // Lê os comandos da entrada até encontrar FIM
    while (fgets(linha, sizeof(linha), stdin) != NULL) {
        sscanf(linha, "%s", comando);

        if (strcmp(linha, "FIM") == 0) {
            break;

        } else if (strcmp(comando, "CIDADE") == 0){
            sscanf(linha, "%s %s", comando, origem);
            comandoCidade(&grafo, origem);

        }  else if (strcmp(comando, "ESTRADA") == 0){
            sscanf(linha, "%s %s %s %d", comando, origem, destino, &distancia);
            comandoEstrada(&grafo, origem, destino, distancia);

        } else if (strcmp(comando, "HASH") == 0){
            sscanf(linha, "%s %s", comando, origem);
            comandoHash(&grafo, origem);

        } else if (strcmp(comando, "VIZINHOS") == 0){
            sscanf(linha, "%s %s", comando, origem);
            comandoVizinhos(&grafo, origem);

        } else if (strcmp(comando, "ROTA") == 0){
            sscanf(linha, "%s %s %s", comando, origem, destino);
            comandoRota(&grafo, origem, destino);
        
        } else if (strcmp(comando, "ALCANCE") == 0){
            sscanf(linha, "%s %s", comando, origem);
            comandoAlcance(&grafo, origem);

        } else if (strcmp(comando, "REGIOES") == 0){
            comandoRegioes(&grafo);

        }
    }

    liberarGrafo(&grafo);
    return 0;
}