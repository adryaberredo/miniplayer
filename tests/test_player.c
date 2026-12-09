#include <assert.h>
#include <stdio.h>
#include "player.h"
#include "musica.h"

/* Teste proprio da dupla (M07): reproduz a tabela do enunciado e confere,
 * a cada passo, a musica atual; depois verifica a posse das musicas, que
 * ficam no heap e continuam validas apos player_destruir. */

/* Cenario do enunciado: A, B, C, anterior, anterior, avancar, D. */
static void tabela_do_enunciado(void) {
    t_musica a = {.id = 1}, b = {.id = 2}, c = {.id = 3}, d = {.id = 4};
    t_player *p = player_criar(); assert(p);

    assert(player_reproduzir(p, &a) == 1 && player_atual(p) == &a);  /* -   | A | -   */
    assert(player_reproduzir(p, &b) == 1 && player_atual(p) == &b);  /* A   | B | -   */
    assert(player_reproduzir(p, &c) == 1 && player_atual(p) == &c);  /* A,B | C | -   */
    assert(player_anterior(p) == 1 && player_atual(p) == &b);        /* A   | B | C   */
    assert(player_anterior(p) == 1 && player_atual(p) == &a);        /* -   | A | C,B */
    assert(player_avancar(p) == 1 && player_atual(p) == &b);         /* A   | B | C   */
    assert(player_reproduzir(p, &d) == 1 && player_atual(p) == &d);  /* A,B | D | -   */
    assert(player_avancar(p) == 0 && player_atual(p) == &d);         /* avanco foi esvaziado */
    assert(player_anterior(p) == 1 && player_atual(p) == &b);
    assert(player_anterior(p) == 1 && player_atual(p) == &a);
    assert(player_anterior(p) == 0 && player_atual(p) == &a);
    player_destruir(p);
}

/* Selecionar a mesma musica nao mexe no avanco, mesmo depois de voltar. */
static void mesma_musica_preserva_avanco(void) {
    t_musica a = {.id = 1}, b = {.id = 2}, c = {.id = 3};
    t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p, &a) && player_reproduzir(p, &b) && player_reproduzir(p, &c));
    assert(player_anterior(p) == 1 && player_atual(p) == &b);
    assert(player_reproduzir(p, &b) == 1 && player_atual(p) == &b);   /* nao-op */
    assert(player_avancar(p) == 1 && player_atual(p) == &c);          /* avanco intacto */
    assert(player_anterior(p) == 1 && player_anterior(p) == 1);
    assert(player_atual(p) == &a);
    player_destruir(p);
}

/* A mesma musica pode aparecer em varias posicoes do historico. */
static void repeticao_no_historico(void) {
    t_musica a = {.id = 1}, b = {.id = 2};
    t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p, &a) && player_reproduzir(p, &b));
    assert(player_reproduzir(p, &a) && player_reproduzir(p, &b));  /* hist: A,B,A */
    assert(player_anterior(p) == 1 && player_atual(p) == &a);
    assert(player_anterior(p) == 1 && player_atual(p) == &b);
    assert(player_anterior(p) == 1 && player_atual(p) == &a);
    assert(player_anterior(p) == 0);
    player_destruir(p);
}

/* Musicas no heap: o player nunca as libera; quem libera e o chamador. */
static void posse_das_musicas(void) {
    t_musica *a = musica_criar(1, "Alfa", "X", 100);
    t_musica *b = musica_criar(2, "Beta", "Y", 200);
    assert(a && b);
    t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p, a) && player_reproduzir(p, b));
    assert(player_anterior(p) == 1 && player_atual(p) == a);
    player_destruir(p);
    /* ainda validas (o sanitizer acusaria uso apos liberacao) */
    assert(a->id == 1 && b->duracao == 200);
    musica_destruir(a);
    musica_destruir(b);
}

/* Estresse: muitas reproducoes, voltar tudo e avancar tudo. */
static void longa_navegacao(void) {
    enum { N = 200 };
    t_musica m[N];
    t_player *p = player_criar(); assert(p);
    for (int i = 0; i < N; i++) { m[i].id = i; assert(player_reproduzir(p, &m[i]) == 1); }
    for (int i = N - 2; i >= 0; i--) { assert(player_anterior(p) == 1); assert(player_atual(p) == &m[i]); }
    assert(player_anterior(p) == 0);
    for (int i = 1; i < N; i++) { assert(player_avancar(p) == 1); assert(player_atual(p) == &m[i]); }
    assert(player_avancar(p) == 0);
    player_destruir(p);
}

int main(void) {
    tabela_do_enunciado();
    mesma_musica_preserva_avanco();
    repeticao_no_historico();
    posse_das_musicas();
    longa_navegacao();
    puts("test_player: OK");
    return 0;
}
