/* Testes incrementais M05 — não acessar campos privados de t_lse/t_elem. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

/* Devolve -1, 0 ou 1 (a subtracao poderia estourar o int). */
static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

/* Registro de teste no lugar de t_musica; ordena por id. */
typedef struct { int id; const char *titulo; } musica_t;
static int comparar_musica(const void *a, const void *b) {
    int x = ((const musica_t *)a)->id, y = ((const musica_t *)b)->id;
    return (x > y) - (x < y);
}

/* Auxiliares: checam a ordem dos ponteiros só pela interface pública. */
static const void *esperados[16];
static int visitas;
static void verificar(void *carga) {
    assert(visitas < 16);
    assert(carga == esperados[visitas]);
    visitas++;
}
/* Confere o tamanho e a ordem dos n nós contra `esperados`. */
static void conferir(t_lse *l, int n) {
    assert(lse_tamanho(l) == n);
    visitas = 0;
    lse_percorrer(l, verificar);
    assert(visitas == n);
}

/* Inserção em lista vazia, no início, no fim e no meio. */
static void teste_vazia_inicio_meio_fim(void) {
    int v5 = 5, v10 = 10, v20 = 20, v25 = 25, v30 = 30, v99 = 99;
    t_lse *l = lse_criar(); assert(l);

    /* lista vazia */
    assert(lse_inserir_ordenado(l, &v20, comparar_int) == 1);
    assert(lse_primeiro(l) == &v20);
    esperados[0] = &v20; conferir(l, 1);

    /* início */
    assert(lse_inserir_ordenado(l, &v10, comparar_int) == 1);
    assert(lse_primeiro(l) == &v10);
    esperados[0] = &v10; esperados[1] = &v20; conferir(l, 2);

    /* fim */
    assert(lse_inserir_ordenado(l, &v30, comparar_int) == 1);
    esperados[0] = &v10; esperados[1] = &v20; esperados[2] = &v30; conferir(l, 3);

    /* meio */
    assert(lse_inserir_ordenado(l, &v25, comparar_int) == 1);
    esperados[0] = &v10; esperados[1] = &v20; esperados[2] = &v25; esperados[3] = &v30;
    conferir(l, 4);

    /* extremos de novo, com mais nós */
    assert(lse_inserir_ordenado(l, &v5, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &v99, comparar_int) == 1);
    esperados[0] = &v5; esperados[1] = &v10; esperados[2] = &v20;
    esperados[3] = &v25; esperados[4] = &v30; esperados[5] = &v99;
    conferir(l, 6);
    assert(lse_primeiro(l) == &v5);

    lse_destruir(l, NULL);   /* cargas locais: só os nós são liberados */
}

/* Estabilidade: iguais ficam na ordem de chegada. */
static void teste_duplicados_estaveis(void) {
    musica_t a={10,"primeira"}, b={10,"segunda"}, c={5,"menor"}, d={10,"terceira"};
    t_lse *l = lse_criar(); assert(l);

    /* o igual entra depois do que já existe */
    assert(lse_inserir_ordenado(l, &a, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_musica) == 1);
    esperados[0] = &a; esperados[1] = &b; conferir(l, 2);

    /* o menor passa à frente */
    assert(lse_inserir_ordenado(l, &c, comparar_musica) == 1);
    esperados[0] = &c; esperados[1] = &a; esperados[2] = &b; conferir(l, 3);

    /* o igual entra depois de todos os iguais */
    assert(lse_inserir_ordenado(l, &d, comparar_musica) == 1);
    esperados[0] = &c; esperados[1] = &a; esperados[2] = &b; esperados[3] = &d;
    conferir(l, 4);

    lse_destruir(l, NULL);

    /* todos iguais: ordem de chegada */
    int x = 7, y = 7, z = 7;
    l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &x, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &y, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &z, comparar_int) == 1);
    esperados[0] = &x; esperados[1] = &y; esperados[2] = &z; conferir(l, 3);
    lse_destruir(l, NULL);
}

/* Entradas inválidas e uso junto com remover/buscar. */
static void teste_invalido_e_reinsercao(void) {
    int a = 10, b = 20, c = 15;
    int chave = 20;

    /* lista NULL */
    assert(lse_inserir_ordenado(NULL, &a, comparar_int) == 0);

    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &a, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_int) == 1);

    /* comparador NULL: falha e a lista não muda */
    assert(lse_inserir_ordenado(l, &c, NULL) == 0);
    esperados[0] = &a; esperados[1] = &b; conferir(l, 2);

    /* o mesmo numa lista vazia */
    t_lse *vazia = lse_criar(); assert(vazia);
    assert(lse_inserir_ordenado(vazia, &a, NULL) == 0);
    assert(lse_tamanho(vazia) == 0);
    assert(lse_primeiro(vazia) == NULL);
    lse_destruir(vazia, NULL);

    /* remover e reinserir mantém a ordem */
    assert(lse_remover(l, &chave, comparar_int) == &b);
    esperados[0] = &a; conferir(l, 1);
    assert(lse_inserir_ordenado(l, &c, comparar_int) == 1);
    assert(lse_inserir_ordenado(l, &b, comparar_int) == 1);
    esperados[0] = &a; esperados[1] = &c; esperados[2] = &b; conferir(l, 3);

    /* esvaziar e inserir de novo */
    assert(lse_remover_inicio(l) == &a);
    assert(lse_remover_inicio(l) == &c);
    assert(lse_remover_inicio(l) == &b);
    assert(lse_tamanho(l) == 0);
    assert(lse_inserir_ordenado(l, &c, comparar_int) == 1);
    esperados[0] = &c; conferir(l, 1);

    /* a busca funciona na lista ordenada */
    assert(lse_buscar(l, &c, comparar_int) == &c);

    lse_destruir(l, NULL);
}

/* Registros inseridos fora de ordem. */
static void teste_registros_de_musica(void) {
    musica_t m3 = {30, "C"}, m1 = {10, "A"}, m2 = {20, "B"}, m0 = {5, "Z"};
    t_lse *l = lse_criar(); assert(l);

    /* chegam embaralhados, saem ordenados por id */
    assert(lse_inserir_ordenado(l, &m3, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &m1, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &m2, comparar_musica) == 1);
    assert(lse_inserir_ordenado(l, &m0, comparar_musica) == 1);
    esperados[0] = &m0; esperados[1] = &m1; esperados[2] = &m2; esperados[3] = &m3;
    conferir(l, 4);

    /* guarda o ponteiro, não uma cópia */
    assert(lse_primeiro(l) == &m0);
    musica_t *p = lse_primeiro(l);
    assert(p->id == 5 && p->titulo == m0.titulo);

    lse_destruir(l, NULL);
}

int main(void) {
    teste_vazia_inicio_meio_fim();
    teste_duplicados_estaveis();
    teste_invalido_e_reinsercao();
    teste_registros_de_musica();
    puts("M05: todos os testes passaram.");
    return 0;
}
