#include "grafo.h"

/* Preenche a matriz com as estradas do mapa usado na demonstração. */
static void ligarCidades(Grafo *grafo, const char *a, const char *b, int km)
{
    int origem = buscarCidade(grafo, a);
    int destino = buscarCidade(grafo, b);

    if (origem >= 0 && destino >= 0) {
        grafo->estradas[origem][destino] = km;
        grafo->estradas[destino][origem] = km;
    }
}

int main(void)
{
    Grafo grafo;
    inicializarGrafo(&grafo);

    comandoCidade(&grafo, "Uberaba");
    comandoCidade(&grafo, "Araxa");
    comandoCidade(&grafo, "Uberlandia");
    comandoCidade(&grafo, "Patos_de_Minas");
    comandoCidade(&grafo, "Ituiutaba");
    comandoCidade(&grafo, "Araxa");

    ligarCidades(&grafo, "Uberaba", "Araxa", 75);
    ligarCidades(&grafo, "Araxa", "Patos_de_Minas", 80);
    ligarCidades(&grafo, "Uberaba", "Uberlandia", 110);
    ligarCidades(&grafo, "Uberlandia", "Patos_de_Minas", 85);
    ligarCidades(&grafo, "Uberaba", "Patos_de_Minas", 180);

    comandoHash(&grafo, "Uberaba");
    comandoHash(&grafo, "Araxa");
    comandoRota(&grafo, "Uberaba", "Patos_de_Minas");
    comandoRota(&grafo, "Araxa", "Uberaba");
    comandoRota(&grafo, "Uberaba", "Ituiutaba");
    comandoRota(&grafo, "Uberaba", "Uberaba");
    comandoRota(&grafo, "Uberaba", "Manaus");
    comandoHash(&grafo, "Manaus");

    liberarGrafo(&grafo);
    return 0;
}
