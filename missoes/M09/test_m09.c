#include <assert.h>
#include <stdio.h>
#include "player.h"
static void integracao(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3};
    t_player *p=player_criar(); assert(p);
    assert(player_proxima(p)==NULL && player_proximo(p)==0);
    assert(player_reproduzir(p,&a)==1);
    assert(player_enfileirar(p,&b)==1 && player_enfileirar(p,&c)==1);
    assert(player_atual(p)==&a && player_proxima(p)==&b);
    assert(player_proxima(p)==&b);
    assert(player_proximo(p)==1 && player_atual(p)==&b);
    assert(player_proxima(p)==&c);
    assert(player_anterior(p)==1 && player_atual(p)==&a);
    assert(player_proxima(p)==&c);
    assert(player_avancar(p)==1 && player_atual(p)==&b);
    assert(player_proxima(p)==&c);
    assert(player_anterior(p)==1 && player_atual(p)==&a);
    assert(player_proximo(p)==1 && player_atual(p)==&c);
    assert(player_avancar(p)==0 && player_proximo(p)==0);
    assert(player_anterior(p)==1 && player_atual(p)==&a);
    player_destruir(p);
    assert(a.id==1 && b.id==2 && c.id==3);
}
static void limites(void) {
    t_musica a={.id=1}, b={.id=2};
    assert(player_enfileirar(NULL,&a)==0);
    assert(player_proxima(NULL)==NULL && player_proximo(NULL)==0);
    t_player *p=player_criar(), *q=player_criar(); assert(p && q);
    assert(player_enfileirar(p,NULL)==0);
    assert(player_enfileirar(p,&a)==1 && player_enfileirar(p,&a)==1);
    assert(player_enfileirar(q,&b)==1);
    assert(player_atual(p)==NULL);
    assert(player_proximo(p)==1 && player_atual(p)==&a);
    assert(player_proxima(p)==&a);
    assert(player_proximo(p)==1 && player_proxima(p)==NULL);
    assert(player_anterior(p)==0);
    assert(player_enfileirar(p,&b)==1);
    assert(player_reproduzir(p,&b)==1 && player_proxima(p)==&b);
    assert(player_anterior(p)==1 && player_atual(p)==&a);
    assert(player_enfileirar(p,&a)==1);
    assert(player_proximo(p)==1 && player_atual(p)==&b);
    assert(player_proxima(p)==&a);
    player_destruir(p);
    assert(player_proxima(q)==&b && player_atual(q)==NULL);
    player_destruir(q);
}

/* ---- testes proprios da dupla (M09) ---- */

/* Frente igual a atual: consome a entrada sem tocar em historico nem avanco. */
static void proximo_igual_a_atual_preserva_pilhas(void) {
    t_musica a={.id=1}, b={.id=2};
    t_player *p=player_criar(); assert(p);
    assert(player_reproduzir(p,&a)==1 && player_reproduzir(p,&b)==1);
    assert(player_anterior(p)==1 && player_atual(p)==&a);   /* avanco: b */
    assert(player_anterior(p)==0);                          /* historico vazio */
    assert(player_enfileirar(p,&a)==1);
    assert(player_proximo(p)==1 && player_atual(p)==&a);    /* consome a entrada */
    assert(player_proxima(p)==NULL);
    assert(player_anterior(p)==0);                          /* nada foi empilhado */
    assert(player_avancar(p)==1 && player_atual(p)==&b);    /* avanco intacto */
    player_destruir(p);
}

/* Frente diferente da atual: a reproducao invalida o avanco. */
static void proximo_diferente_invalida_avanco(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3};
    t_player *p=player_criar(); assert(p);
    assert(player_reproduzir(p,&a)==1 && player_reproduzir(p,&b)==1);
    assert(player_anterior(p)==1 && player_atual(p)==&a);   /* avanco: b */
    assert(player_enfileirar(p,&c)==1);
    assert(player_proximo(p)==1 && player_atual(p)==&c);
    assert(player_avancar(p)==0);                           /* avanco foi limpo */
    assert(player_anterior(p)==1 && player_atual(p)==&a);   /* historico: a */
    assert(player_proxima(p)==NULL);
    player_destruir(p);
}

/* Reproduzir direto nao consome a fila; navegar tambem nao. */
static void selecao_direta_e_navegacao_nao_consomem_fila(void) {
    t_musica a={.id=1}, b={.id=2}, c={.id=3}, x={.id=9};
    t_player *p=player_criar(); assert(p);
    assert(player_reproduzir(p,&a)==1);
    assert(player_enfileirar(p,&b)==1 && player_enfileirar(p,&c)==1);
    assert(player_reproduzir(p,&x)==1 && player_proxima(p)==&b);
    assert(player_anterior(p)==1 && player_proxima(p)==&b);
    assert(player_avancar(p)==1 && player_proxima(p)==&b);
    assert(player_reproduzir(p,&b)==1 && player_proxima(p)==&b); /* b esta tocando e ainda na fila */
    assert(player_proximo(p)==1 && player_atual(p)==&b && player_proxima(p)==&c);
    player_destruir(p);
}

/* Fila grande: ordem FIFO, historico e avanco com muitas entradas. */
static void fifo_grande_e_navegacao(void) {
    enum { N = 50 };
    t_musica ms[N];
    for (int i = 0; i < N; i++) ms[i].id = i;
    t_player *p=player_criar(); assert(p);
    for (int i = 0; i < N; i++) assert(player_enfileirar(p,&ms[i])==1);
    assert(player_atual(p)==NULL);
    for (int i = 0; i < N; i++) {
        assert(player_proxima(p)==&ms[i]);
        assert(player_proximo(p)==1 && player_atual(p)==&ms[i]);
    }
    assert(player_proxima(p)==NULL && player_proximo(p)==0);
    for (int i = N - 2; i >= 0; i--) assert(player_anterior(p)==1 && player_atual(p)==&ms[i]);
    assert(player_anterior(p)==0);
    for (int i = 1; i < N; i++) assert(player_avancar(p)==1 && player_atual(p)==&ms[i]);
    assert(player_avancar(p)==0 && player_proxima(p)==NULL);
    player_destruir(p);
}

/* Duplicatas consecutivas e destruicao com fila nao vazia. */
static void duplicatas_e_destruicao_com_fila_cheia(void) {
    t_musica a={.id=1}, b={.id=2};
    t_player *p=player_criar(); assert(p);
    for (int i = 0; i < 3; i++) assert(player_enfileirar(p,&a)==1);
    assert(player_proximo(p)==1 && player_atual(p)==&a);
    assert(player_proximo(p)==1 && player_proximo(p)==1);   /* consome as duas restantes */
    assert(player_proxima(p)==NULL && player_anterior(p)==0);
    assert(player_enfileirar(p,&b)==1 && player_enfileirar(p,&a)==1);
    player_destruir(p);                                     /* fila nao vazia */
    assert(a.id==1 && b.id==2);
}

int main(void) {
    integracao(); limites();
    proximo_igual_a_atual_preserva_pilhas();
    proximo_diferente_invalida_avanco();
    selecao_direta_e_navegacao_nao_consomem_fila();
    fifo_grande_e_navegacao();
    duplicatas_e_destruicao_com_fila_cheia();
    puts("M09: testes aprovados.");
    return 0;
}
