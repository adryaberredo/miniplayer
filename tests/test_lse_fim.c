#include <assert.h>
#include <stdio.h>
#include "lse.h"

/* Teste proprio da M08: o ponteiro `fim` e privado, entao so a interface
 * publica o revela. Depois de cada mutacao, conferimos ordem e tamanho por
 * lse_percorrer e checamos que inserir no fim continua ligando ao ultimo no
 * certo (se `fim` ficasse desatualizado, a insercao se perderia). */

static int cmp(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

static int *esperado[32];
static int idx;
static void ver(void *c) { assert(idx < 32); assert(c == esperado[idx]); idx++; }

#define CONFERE(l, ...) do { \
    int *e_[] = {__VA_ARGS__}; int n_ = (int)(sizeof e_ / sizeof e_[0]); \
    for (int i_ = 0; i_ < n_; i_++) esperado[i_] = e_[i_]; \
    idx = 0; lse_percorrer(l, ver); \
    assert(idx == n_); assert(lse_tamanho(l) == n_); } while (0)

#define VAZIA(l) do { idx = 0; lse_percorrer(l, ver); assert(idx == 0); \
    assert(lse_tamanho(l) == 0 && lse_primeiro(l) == NULL); } while (0)

/* Remover o unico no zera fim; inserir no fim depois funciona. */
static void unico_no(void) {
    int a = 1, b = 2, c = 3;
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_fim(l, &a) == 1);
    assert(lse_remover_inicio(l) == &a);
    VAZIA(l);
    assert(lse_inserir_fim(l, &b) == 1);
    assert(lse_remover(l, &b, cmp) == &b);
    VAZIA(l);
    assert(lse_inserir_fim(l, &c) == 1);
    CONFERE(l, &c);
    lse_destruir(l, NULL);
}

/* Remover o ultimo por chave faz o fim recuar. */
static void remover_ultimo(void) {
    int a = 1, b = 2, c = 3, d = 4;
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_fim(l, &a) && lse_inserir_fim(l, &b) && lse_inserir_fim(l, &c));
    assert(lse_remover(l, &c, cmp) == &c);
    CONFERE(l, &a, &b);
    assert(lse_inserir_fim(l, &d) == 1);          /* deve entrar depois de b */
    CONFERE(l, &a, &b, &d);
    assert(lse_remover(l, &b, cmp) == &b);        /* meio: fim nao muda */
    assert(lse_inserir_fim(l, &c) == 1);
    CONFERE(l, &a, &d, &c);
    lse_destruir(l, NULL);
}

/* inserir_inicio em lista vazia define o fim; inserir_fim depois anexa. */
static void inicio_define_fim(void) {
    int a = 1, b = 2, c = 3;
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_inicio(l, &a) == 1);
    assert(lse_inserir_fim(l, &b) == 1);
    assert(lse_inserir_inicio(l, &c) == 1);
    CONFERE(l, &c, &a, &b);
    lse_destruir(l, NULL);
}

/* inserir_ordenado: no fim (inclusive empate) e em lista vazia atualizam fim. */
static void ordenado_atualiza_fim(void) {
    int a = 1, b = 5, c = 5, d = 9, e = 7;
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l, &b, cmp) == 1);   /* lista vazia */
    assert(lse_inserir_fim(l, &d) == 1);
    CONFERE(l, &b, &d);
    assert(lse_inserir_ordenado(l, &c, cmp) == 1);   /* empate: depois do 5 */
    CONFERE(l, &b, &c, &d);
    assert(lse_inserir_ordenado(l, &e, cmp) == 1);   /* meio */
    int f = 20;
    assert(lse_inserir_ordenado(l, &f, cmp) == 1);   /* novo ultimo */
    assert(lse_inserir_fim(l, &a) == 1);             /* vai depois do 20, sem reordenar */
    CONFERE(l, &b, &c, &e, &d, &f, &a);
    lse_destruir(l, NULL);
}

/* Sequencia longa e mista contra um modelo simples (vetor). */
static void estresse(void) {
    enum { N = 30 };
    int v[N];
    int *modelo[N]; int n = 0;
    t_lse *l = lse_criar(); assert(l);
    for (int i = 0; i < N; i++) v[i] = i;
    for (int i = 0; i < N; i++) {
        assert(lse_inserir_fim(l, &v[i]) == 1); modelo[n++] = &v[i];
        if (i % 3 == 2) {                       /* tira o inicio */
            assert(lse_remover_inicio(l) == modelo[0]);
            for (int k = 1; k < n; k++) modelo[k - 1] = modelo[k];
            n--;
        }
        if (i % 5 == 4) {                       /* tira o ultimo por chave */
            assert(lse_remover(l, modelo[n - 1], cmp) == modelo[n - 1]);
            n--;
        }
        assert(lse_tamanho(l) == n);
        idx = 0; for (int k = 0; k < n; k++) esperado[k] = modelo[k];
        lse_percorrer(l, ver); assert(idx == n);
    }
    while (n > 0) {
        assert(lse_remover_inicio(l) == modelo[0]);
        for (int k = 1; k < n; k++) modelo[k - 1] = modelo[k];
        n--;
    }
    VAZIA(l);
    int z = 99; assert(lse_inserir_fim(l, &z) == 1); CONFERE(l, &z);
    lse_destruir(l, NULL);
}

int main(void) {
    unico_no(); remover_ultimo(); inicio_define_fim();
    ordenado_atualiza_fim(); estresse();
    puts("test_lse_fim: OK");
    return 0;
}
