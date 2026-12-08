#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include "musica.h"
#include "lse.h"
#include "persistencia.h"
#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif
#define ARQ "build/m10_teste.txt"
static void escrever(const char *s) {
    FILE *f = fopen(ARQ, "wb"); assert(f);
    assert(fputs(s, f) >= 0); assert(fclose(f) == 0);
}
static const t_musica esperado[] = {{1,"Aquarela","Toquinho",240},{2,"Asa Branca","Luiz Gonzaga",180},{1,"Aquarela","Toquinho",240}};
static int i;
static void conferir(void *v) {
    const t_musica *m = v; assert(m && i < 3);
    assert(m->id == esperado[i].id && m->duracao == esperado[i].duracao);
    assert(strcmp(m->titulo, esperado[i].titulo)==0);
    assert(strcmp(m->artista, esperado[i].artista)==0); ++i;
}

/* ---- testes proprios da dupla (M10) ---- */

static void escrever_bytes(const void *dados, size_t n) {
    FILE *f = fopen(ARQ, "wb"); assert(f);
    assert(fwrite(dados, 1, n, f) == n); assert(fclose(f) == 0);
}
static int rejeita(const char *conteudo) { escrever(conteudo); return biblioteca_carregar(ARQ) == NULL; }
static int arquivo_preservado(void) {
    char linha[64]; FILE *f = fopen(ARQ, "r"); assert(f);
    int ok = fgets(linha, sizeof linha, f) != NULL && strcmp(linha, "preservar\n") == 0;
    assert(fclose(f) == 0); return ok;
}
static void texto_n(char *dest, size_t n) { memset(dest, 'x', n); dest[n] = '\0'; }

static void teste_proprio(void) {
    char linha[400], t79[80], t80[81];
    texto_n(t79, 79); texto_n(t80, 80);

    /* limites de int, sinal '+', zero, UTF-8 (bytes) e tamanho maximo 79 */
    snprintf(linha, sizeof linha, "%d;A;B;0\n%d;Pagode \xc3\xa9 bom;%s;%d\n+5;E;F;+7\n", INT_MIN, INT_MAX, t79, INT_MAX);
    escrever(linha);
    t_lse *r = biblioteca_carregar(ARQ); assert(r && lse_tamanho(r) == 3);
    t_musica *m = lse_primeiro(r); assert(m->id == INT_MIN && m->duracao == 0);
    lse_destruir(r, musica_destruir);
    escrever("1;A;B;1\r\n2;C;D;2");                              /* CRLF e sem quebra final */
    r = biblioteca_carregar(ARQ); assert(r && lse_tamanho(r) == 2); lse_destruir(r, musica_destruir);
    escrever_bytes("", 0);                                        /* zero bytes: biblioteca vazia */
    r = biblioteca_carregar(ARQ); assert(r && lse_tamanho(r) == 0); lse_destruir(r, musica_destruir);

    /* rejeicoes: nenhuma deve devolver lista */
    assert(rejeita(" 1;A;B;1\n"));  assert(rejeita("1;A;B; 1\n"));  assert(rejeita("1;A;B;1 \n"));
    assert(rejeita("+;A;B;1\n"));   assert(rejeita("1;A;B;+\n"));   assert(rejeita("1;A;B;\n"));
    assert(rejeita(";A;B;1\n"));    assert(rejeita("1;A;;1\n"));    assert(rejeita("1;A;B;1;\n"));
    assert(rejeita("0x10;A;B;1\n")); assert(rejeita("1;A;B;1.5\n")); assert(rejeita("\n"));
    assert(rejeita("2147483648;A;B;1\n")); assert(rejeita("-2147483649;A;B;1\n")); assert(rejeita("1;A;B;2147483648\n"));
    assert(rejeita("1;A\rX;B;1\n")); assert(rejeita("1;A;B;1\r")); assert(rejeita("1;A;B;1\r\r\n"));
    snprintf(linha, sizeof linha, "1;%s;B;1\n", t80); assert(rejeita(linha));   /* titulo com 80 bytes */
    snprintf(linha, sizeof linha, "1;A;%s;1\n", t80); assert(rejeita(linha));   /* artista com 80 bytes */
    snprintf(linha, sizeof linha, "1;%s;B;1\n", t79); escrever(linha);
    r = biblioteca_carregar(ARQ); assert(r && lse_tamanho(r) == 1); lse_destruir(r, musica_destruir);
    escrever("1;A;B;1\n2;C;D;2\n3;E;F;3\n4;G;H\n");                           /* erro na 4a: lista parcial liberada */
    assert(biblioteca_carregar(ARQ) == NULL);

    /* salvar: registros invalidos nao podem apagar o arquivo existente */
    t_musica ok1 = {1, "T", "A", 10}, tit_vazio = {2, "", "A", 10}, dur_neg = {3, "T", "A", -1};
    t_musica art_cr = {4, "T", "A\rB", 10}, art_pv = {5, "T", "A;B", 10}, tit_nl = {6, "T\nX", "A", 10};
    t_musica sem_nul = {7, "T", "A", 10}; memset(sem_nul.titulo, 'x', sizeof sem_nul.titulo);   /* 80 bytes, sem '\0' */
    t_musica *ruins[] = {&tit_vazio, &dur_neg, &art_cr, &art_pv, &tit_nl, &sem_nul, NULL};
    for (size_t j = 0; j < sizeof ruins / sizeof *ruins; j++) {
        t_lse *l = lse_criar(); assert(l);
        assert(lse_inserir_fim(l, &ok1) == 1);                       /* primeiro valido... */
        assert(lse_inserir_fim(l, ruins[j]) == 1);                   /* ...ultimo invalido */
        escrever("preservar\n");
        assert(biblioteca_salvar(l, ARQ) == 0);
        assert(arquivo_preservado());
        lse_destruir(l, NULL);
    }
    t_lse *l = lse_criar(); assert(l && lse_inserir_fim(l, &ok1) == 1);
    assert(biblioteca_salvar(l, "") == 0);
    assert(biblioteca_salvar(l, "build/pasta_inexistente/x.txt") == 0);
    lse_destruir(l, NULL);

    /* salvar nao altera a lista; carregar duas vezes gera listas independentes */
    l = lse_criar(); assert(l);
    for (int j = 0; j < 3; j++) {
        t_musica *n = musica_criar(-j, "Titulo", "Artista", j); assert(n && lse_inserir_fim(l, n) == 1);
    }
    void *primeiro = lse_primeiro(l);
    assert(biblioteca_salvar(l, ARQ) == 1);
    assert(lse_tamanho(l) == 3 && lse_primeiro(l) == primeiro);
    t_lse *r1 = biblioteca_carregar(ARQ), *r2 = biblioteca_carregar(ARQ);
    assert(r1 && r2 && lse_tamanho(r1) == 3 && lse_tamanho(r2) == 3);
    assert(lse_primeiro(r1) != lse_primeiro(r2) && lse_primeiro(r1) != primeiro);
    assert(((t_musica *)lse_primeiro(r1))->id == 0 && ((t_musica *)lse_primeiro(r2))->id == 0);
    lse_destruir(r1, musica_destruir); lse_destruir(r2, musica_destruir); lse_destruir(l, musica_destruir);
    assert(remove(ARQ) == 0);
}

int main(void) {
    t_lse *l = lse_criar(); assert(l);
    assert(biblioteca_salvar(l, ARQ)==1);
    t_lse *r = biblioteca_carregar(ARQ); assert(r && lse_tamanho(r)==0);
    lse_destruir(r, musica_destruir);
    for (int j=0;j<3;j++) {
        t_musica *m=musica_criar(esperado[j].id, esperado[j].titulo, esperado[j].artista, esperado[j].duracao);
        assert(m && lse_inserir_fim(l,m)==1);
    }
    assert(biblioteca_salvar(l,ARQ)==1);
    FILE *f=fopen(ARQ,"r"); assert(f);
    char linha[256];
    assert(fgets(linha,sizeof linha,f) && strcmp(linha,"1;Aquarela;Toquinho;240\n")==0);
    assert(fclose(f)==0);
    i=0; lse_percorrer(l,conferir); assert(i==3);
    lse_destruir(l,musica_destruir);
    r=biblioteca_carregar(ARQ); assert(r && lse_tamanho(r)==3);
    i=0; lse_percorrer(r,conferir); assert(i==3); lse_destruir(r,musica_destruir);
    escrever("1;Aquarela;Toquinho;240\r\n2;Asa Branca;Luiz Gonzaga;180\n1;Aquarela;Toquinho;240");
    r=biblioteca_carregar(ARQ); assert(r); i=0; lse_percorrer(r,conferir); assert(i==3); lse_destruir(r,musica_destruir);
    const char *invalidos[]={"1;A;B;-1\n","x;A;B;1\n","1;;B;1\n","1;A;B;1;extra\n","1;A;B\n","1;A;B;999999999999999999999\n","1;A;B;1\n\n","1;A;B;1\n2;C;D;x\n","1;A;B;1x\n"};
    for(size_t j=0;j<sizeof invalidos/sizeof *invalidos;j++){ escrever(invalidos[j]); assert(biblioteca_carregar(ARQ)==NULL); }
    f=fopen(ARQ,"wb"); assert(f); assert(fputs("1;",f)>=0); for(int j=0;j<300;j++) assert(fputc('a',f)!=EOF); assert(fputs(";B;1\n",f)>=0); assert(fclose(f)==0); assert(!biblioteca_carregar(ARQ));
    f=fopen(ARQ,"wb"); assert(f); const char bin[]="1;A\0X;B;1\n"; assert(fwrite(bin,1,sizeof bin-1,f)==sizeof bin-1); assert(fclose(f)==0); assert(!biblioteca_carregar(ARQ));
    l=lse_criar(); assert(l); t_musica *m=musica_criar(3,"A;B","C",1); assert(m && lse_inserir_fim(l,m));
    escrever("preservar\n"); assert(!biblioteca_salvar(l,ARQ)); f=fopen(ARQ,"r"); assert(f); assert(fgets(linha,sizeof linha,f) && strcmp(linha,"preservar\n")==0); assert(fclose(f)==0);
    assert(!biblioteca_salvar(l,NULL)); assert(!biblioteca_salvar(NULL,ARQ)); assert(!biblioteca_carregar(NULL));
    lse_destruir(l,musica_destruir); assert(remove(ARQ)==0); assert(!biblioteca_carregar(ARQ));
    teste_proprio();
    puts("M10: testes passaram"); return 0;
}
