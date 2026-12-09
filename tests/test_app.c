/* Teste proprio M11: aplicacao de menu, duas execucoes e arquivo invalido.
 * Cada "execucao" roda miniplayer_executar com um roteiro de comandos. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "miniplayer.h"
#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif

#define ARQ "build/app_teste.txt"
#define ENT "build/app_entrada.txt"
#define SAI "build/app_saida.txt"

static char saida[16384];

/* Roda o roteiro e devolve o status; a saida fica em 'saida'. */
static int rodar(const char *roteiro) {
    FILE *e = fopen(ENT, "wb"); assert(e);
    assert(fputs(roteiro, e) >= 0); assert(fclose(e) == 0);
    e = fopen(ENT, "r"); assert(e);
    FILE *o = fopen(SAI, "w"); assert(o);
    int st = miniplayer_executar(e, o, ARQ);
    assert(fclose(e) == 0); assert(fclose(o) == 0);
    o = fopen(SAI, "r"); assert(o);
    size_t n = fread(saida, 1, sizeof saida - 1, o); saida[n] = '\0';
    assert(fclose(o) == 0);
    return st;
}
static int tem(const char *t) { return strstr(saida, t) != NULL; }
static void escrever(const char *c) {
    FILE *f = fopen(ARQ, "wb"); assert(f); assert(fputs(c, f) >= 0); assert(fclose(f) == 0);
}

int main(void) {
    remove(ARQ);

    /* estruturas vazias e entradas invalidas: nada encerra o programa */
    assert(rodar("2\n3\n4\n5\n7\n8\n9\n10\nabc\n99\n\n3 4\n0\n") == 0);
    assert(tem("Biblioteca vazia.") && tem("Opcao invalida.") && tem("Fila vazia")
           && tem("Nao ha musica anterior.") && tem("Atual: (nenhuma)"));
    remove(ARQ);   /* a saida salvou uma biblioteca vazia: partimos do zero */

    /* 1a execucao: cadastro com casos limite (ID negativo/INT_MIN, 79 bytes) e saida */
    char r[2048], t79[80], t80[81];
    memset(t79, 'x', 79); t79[79] = '\0'; memset(t80, 'y', 80); t80[80] = '\0';
    snprintf(r, sizeof r,
        "1\n-2147483648\nA\nArtista A\n10\n"          /* INT_MIN */
        "1\n2\n%s\nB\n20\n"                           /* 79 bytes: aceito */
        "1\n3\n%s\nB\n20\n"                           /* 80 bytes: recusado */
        "1\n2\nOutra\nZ\n5\n"                         /* ID duplicado */
        "1\n4\nA;B\nZ\n5\n"                           /* ';' no titulo */
        "1\n4\nC\nZ\n-1\n"                            /* duracao negativa */
        "1\n4\nC\nZ\n2147483648\n"                    /* fora do intervalo de int */
        "6\n-2147483648\n6\n2\n6\n999\n"              /* enfileira A, B; ID inexistente */
        "8\n8\n8\n"                                   /* A, B, depois fila vazia */
        "9\n10\n2\n0\n", t79, t80);
    assert(rodar(r) == 0);
    assert(tem("Musica cadastrada.") && tem("Ja existe musica com o ID 2")
           && tem("Titulo invalido") && tem("Duracao nao pode ser negativa")
           && tem("Valor invalido") && tem("Nao existe musica com o ID 999")
           && tem("Fila vazia") && tem("Biblioteca salva em " ARQ " (2 musicas)"));

    /* 2a execucao: a biblioteca volta do arquivo, na ordem, e o player comeca vazio */
    assert(rodar("2\n5\n7\n0\n") == 0);
    assert(tem("Biblioteca carregada de " ARQ " (2 musicas)") && tem("#1  id=-2147483648")
           && tem("#2  id=2") && tem("Atual: (nenhuma)") && tem("Proxima: (nenhuma)"));

    /* arquivo invalido na inicializacao: sessao vazia e arquivo intacto (nao e sobrescrito na saida) */
    escrever("1;A;B;1\nlixo\n");
    assert(rodar("2\n0\n") == 0);
    assert(tem("invalido; iniciando vazio") && tem("Biblioteca vazia."));
    FILE *f = fopen(ARQ, "rb"); assert(f);
    char depois[64]; size_t n = fread(depois, 1, sizeof depois - 1, f); depois[n] = '\0';
    assert(fclose(f) == 0); assert(strcmp(depois, "1;A;B;1\nlixo\n") == 0);

    /* carregar (12) falhando no meio da sessao: musica, atual e fila continuam */
    remove(ARQ);
    assert(rodar("1\n7\nG\nH\n30\n4\n7\n6\n7\n12\n5\n7\n2\n11\n0\n") == 0);
    assert(tem("Falha ao carregar " ARQ "; sessao atual preservada."));
    assert(tem("Atual: [7] G - H (30s)") && tem("Proxima: [7] G - H (30s)") && tem("#1  id=7"));
    assert(tem("Biblioteca salva em " ARQ " (1 musicas)"));

    remove(ARQ); remove(ENT); remove(SAI);
    puts("test_app: OK");
    return 0;
}
