/* Verificacao EXTRA (opcional) de falha de alocacao - M09 e M10.
 * Os testes das missoes nao simulam falha de malloc. Este programa intercepta
 * malloc/free do codigo da dupla (--wrap, GNU ld; Linux/Git Bash/MSYS2; nao
 * funciona no macOS) e faz falhar CADA malloc, um por vez, conferindo que:
 *   - player_criar e biblioteca_carregar nao deixam nada alocado;
 *   - player_proximo/anterior/avancar/reproduzir/enfileirar preservam o estado;
 *   - biblioteca_carregar fecha o arquivo (so verificado onde existe /proc).
 * Uso (na raiz do projeto):
 *   mkdir -p build
 *   gcc -std=c11 -g -Iinclude -Wl,--wrap=malloc,--wrap=free tests/inj_falha_alocacao.c \
 *       src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c \
 *       -o build/inj_falha_alocacao && ./build/inj_falha_alocacao
 */
#include <assert.h>
#include <dirent.h>
#include <stdio.h>
#include <stdlib.h>
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"
extern void *__real_malloc(size_t);
extern void __real_free(void *);
static long falha_em = -1, contador = 0, vivos = 0;
void *__wrap_malloc(size_t n) {
    contador++;
    if (falha_em > 0 && contador == falha_em) return NULL;
    void *p = __real_malloc(n); if (p) vivos++; return p;
}
void __wrap_free(void *p) { if (p) vivos--; __real_free(p); }
static void armar(long k) { falha_em = k; contador = 0; }
static int fds(void) { int n = 0; DIR *d = opendir("/proc/self/fd"); if (!d) return -1; /* sem /proc: nao verifica */ while (readdir(d)) n++; closedir(d); return n; }

int main(void) {
    /* (a) player_criar: falha em CADA malloc -> NULL e nada vivo */
    int k = 1;
    for (;; k++) {
        vivos = 0; armar(k);
        t_player *p = player_criar();
        if (p == NULL) { assert(vivos == 0); continue; }
        falha_em = -1; player_destruir(p); assert(vivos == 0); break;
    }
    printf("(a) player_criar: %d mallocs; falha em cada um libera tudo\n", k - 1);

    t_musica a = {.id=1}, b = {.id=2}, c = {.id=3};
    /* (b) player_proximo: empilhar no historico falha -> fila e estado intactos */
    falha_em = -1; t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p, &a) == 1 && player_enfileirar(p, &b) == 1);
    armar(1);
    assert(player_proximo(p) == 0);
    falha_em = -1;
    assert(player_atual(p) == &a && player_proxima(p) == &b && player_anterior(p) == 0);
    assert(player_proximo(p) == 1 && player_atual(p) == &b && player_anterior(p) == 1 && player_atual(p) == &a);
    player_destruir(p);
    puts("(b) player_proximo com falha: fila, atual e historico preservados");

    /* (c) player_enfileirar com falha: fila intacta */
    p = player_criar(); assert(p && player_enfileirar(p, &b) == 1);
    armar(1); assert(player_enfileirar(p, &c) == 0); falha_em = -1;
    assert(player_proxima(p) == &b && player_proximo(p) == 1 && player_proxima(p) == NULL);
    player_destruir(p);
    puts("(c) player_enfileirar com falha: fila preservada");

    /* (d) anterior / avancar / reproduzir com falha: estado (inclusive avanco) preservado */
    p = player_criar(); assert(p);
    assert(player_reproduzir(p, &a) && player_reproduzir(p, &b));      /* hist: a | atual b */
    armar(1); assert(player_anterior(p) == 0); falha_em = -1;
    assert(player_atual(p) == &b);
    assert(player_anterior(p) == 1 && player_atual(p) == &a);          /* avanco: b */
    armar(1); assert(player_reproduzir(p, &c) == 0); falha_em = -1;
    assert(player_atual(p) == &a);
    assert(player_avancar(p) == 1 && player_atual(p) == &b);           /* avanco continuava intacto */
    assert(player_anterior(p) == 1);
    armar(1); assert(player_avancar(p) == 0); falha_em = -1;
    assert(player_atual(p) == &a && player_avancar(p) == 1 && player_atual(p) == &b);
    player_destruir(p);
    puts("(d) anterior/avancar/reproduzir com falha: estado preservado");

    /* (e) biblioteca_carregar: falha em CADA malloc -> NULL, nada vivo, arquivo fechado */
    {
        t_lse *l = lse_criar(); assert(l);
        for (int j = 1; j <= 3; j++) { t_musica *m = musica_criar(j, "T", "A", j); assert(m && lse_inserir_fim(l, m)); }
        assert(biblioteca_salvar(l, "build/inj_biblioteca.txt") == 1);
        lse_destruir(l, musica_destruir);
    }
    int fd0 = fds(); int n;
    for (n = 1;; n++) {
        vivos = 0; armar(n);
        t_lse *r = biblioteca_carregar("build/inj_biblioteca.txt");
        falha_em = -1;
        if (r == NULL) { assert(vivos == 0); continue; }
        assert(lse_tamanho(r) == 3); lse_destruir(r, musica_destruir); assert(vivos == 0); break;
    }
    assert(fds() == fd0);
    printf("(e) biblioteca_carregar: %d mallocs; falha em cada um libera tudo e fecha o arquivo\n", n - 1);
    puts("INJECAO: tudo certo");
    return 0;
}
