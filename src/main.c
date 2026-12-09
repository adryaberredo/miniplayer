#include "miniplayer.h"
#include <stdio.h>

/* Uso: ./build/miniplayer [arquivo]   (padrao: biblioteca.txt) */
int main(int argc, char **argv) {
    const char *caminho = argc > 1 ? argv[1] : "biblioteca.txt";
    miniplayer_exibir_apresentacao();
    return miniplayer_executar(stdin, stdout, caminho);
}
