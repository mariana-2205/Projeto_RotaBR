#include "grafo.h"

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

    comandoEstrada(&grafo, "Uberaba", "Araxa", 75);
    comandoEstrada(&grafo, "Araxa", "Patos_de_Minas", 80);
    comandoEstrada(&grafo, "Uberaba", "Uberlandia", 110);
    comandoEstrada(&grafo, "Uberlandia", "Patos_de_Minas", 85);
    comandoEstrada(&grafo, "Uberaba", "Patos_de_Minas", 180);

    comandoEstrada(&grafo, "Frutal", "Iturama", 130);

    comandoHash(&grafo, "Uberaba");
    comandoHash(&grafo, "Araxa");
    comandoRota(&grafo, "Uberaba", "Patos_de_Minas");
    comandoRota(&grafo, "Araxa", "Uberaba");
    comandoRota(&grafo, "Uberaba", "Ituiutaba");
    comandoRota(&grafo, "Uberaba", "Uberaba");
    comandoRota(&grafo, "Uberaba", "Manaus");
    comandoHash(&grafo, "Manaus");

    comandoVizinhos(&grafo, "Uberaba");
    comandoVizinhos(&grafo, "Ituiutaba");
    comandoVizinhos(&grafo, "Manaus");

    comandoAlcance(&grafo, "Uberaba");
    comandoAlcance(&grafo, "Frutal");
    comandoAlcance(&grafo, "Ituiutaba");

    comandoRegioes(&grafo);

    liberarGrafo(&grafo);
    return 0;
}
