#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "fila.h"

static int liberadas;
static void contar(void *c) { liberadas++; free(c); }

static void basico(void) {
    t_fila *f = fila_criar(); assert(f != NULL);
    int a=1,b=2; assert(fila_enfileirar(f,&a)); assert(fila_enfileirar(f,&b));
    assert(fila_desenfileirar(f)==&a); assert(fila_desenfileirar(f)==&b);
    assert(fila_desenfileirar(f)==NULL);
    fila_destruir(f,NULL);
}

/* Teste proprio (M08): FIFO intercalado, reuso apos esvaziar (o `fim` da
 * lista precisa voltar ao estado vazio) e muitas insercoes. */
static void intercalado(void) {
    int v[8] = {1,2,3,4,5,6,7,8};
    t_fila *f = fila_criar(); assert(f);
    assert(fila_enfileirar(f,&v[0]) && fila_enfileirar(f,&v[1]) && fila_enfileirar(f,&v[2]));
    assert(fila_frente(f)==&v[0]);
    assert(fila_desenfileirar(f)==&v[0]);
    assert(fila_desenfileirar(f)==&v[1]);
    assert(fila_enfileirar(f,&v[3])==1);
    assert(fila_frente(f)==&v[2]);
    assert(fila_desenfileirar(f)==&v[2]);
    assert(fila_desenfileirar(f)==&v[3]);
    assert(fila_desenfileirar(f)==NULL && fila_frente(f)==NULL);
    /* reuso depois de esvaziar */
    assert(fila_enfileirar(f,&v[4])==1);
    assert(fila_frente(f)==&v[4]);
    assert(fila_enfileirar(f,&v[5])==1);
    assert(fila_desenfileirar(f)==&v[4]);
    assert(fila_desenfileirar(f)==&v[5]);
    assert(fila_desenfileirar(f)==NULL);
    fila_destruir(f,NULL);
}

static void muitos(void) {
    enum { N = 1000 };
    static int v[N];
    t_fila *f = fila_criar(); assert(f);
    for (int i = 0; i < N; i++) { v[i] = i; assert(fila_enfileirar(f,&v[i])==1); }
    for (int i = 0; i < N; i++) assert(fila_desenfileirar(f)==&v[i]);
    assert(fila_desenfileirar(f)==NULL);
    fila_destruir(f,NULL);
}

static void destruir_com_restantes(void) {
    t_fila *f = fila_criar(); assert(f);
    for (int i = 0; i < 3; i++) assert(fila_enfileirar(f, malloc(4))==1);
    void *x = fila_desenfileirar(f); free(x);   /* quem retira e dono */
    fila_destruir(f, contar);
    assert(liberadas == 2);
}

int main(void) {
    basico(); intercalado(); muitos(); destruir_com_restantes();
    puts("test_fila: OK"); return 0;
}
