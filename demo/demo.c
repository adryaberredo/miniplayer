/* Demonstracao M09/M10 (programa separado; nao altera miniplayer.c).
 *
 *   ./build/demo m09                 fila integrada ao player (M09)
 *   ./build/demo salvar ARQUIVO      grava a biblioteca de exemplo (M10)
 *   ./build/demo carregar ARQUIVO    carrega em OUTRA execucao e toca (M10)
 *
 * Propriedade: a BIBLIOTECA (lista) e dona das musicas; o player so guarda
 * referencias. Na saida: destruir o player antes da biblioteca. */
#include <stdio.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"

static int comparar_id(const void *carga, const void *chave) {
    return ((const t_musica *)carga)->id - *(const int *)chave;
}

static void mostrar(void *carga) {
    const t_musica *m = carga;
    printf("  [%d] %s - %s (%ds)\n", m->id, m->titulo, m->artista, m->duracao);
}

static void listar(const char *titulo, const t_lse *b) {
    printf("%s (%d musicas):\n", titulo, lse_tamanho(b));
    lse_percorrer(b, mostrar);
}

static void situacao(const char *acao, const t_player *p) {
    const t_musica *a = player_atual(p);
    const t_musica *n = player_proxima(p);
    printf("%-22s atual=%s | proxima=%s\n", acao,
           a ? a->titulo : "-", n ? n->titulo : "-");
}

static t_lse *biblioteca_exemplo(void) {
    t_lse *b = lse_criar();
    if (b == NULL) return NULL;
    struct { int id; const char *t, *a; int d; } dados[] = {
        {1, "Aquarela", "Toquinho", 240},
        {2, "Asa Branca", "Luiz Gonzaga", 180},
        {3, "Garota de Ipanema", "Tom Jobim", 195},
    };
    for (size_t i = 0; i < sizeof dados / sizeof *dados; i++) {
        t_musica *m = musica_criar(dados[i].id, dados[i].t, dados[i].a, dados[i].d);
        if (m == NULL || !lse_inserir_fim(b, m)) {
            musica_destruir(m);
            lse_destruir(b, musica_destruir);
            return NULL;
        }
    }
    return b;
}

/* Troca biblioteca e player por uma biblioteca carregada do arquivo.
 * Tudo que pode falhar acontece ANTES de descartar o que esta em uso:
 * se a carga ou a criacao do novo player falhar, o estado antigo fica
 * intacto. Depois do sucesso: player antigo primeiro, entao as musicas. */
static int substituir(t_lse **biblioteca, t_player **player, const char *caminho) {
    t_lse *nova = biblioteca_carregar(caminho);
    if (nova == NULL) return 0;
    t_player *novo = player_criar();
    if (novo == NULL) {
        lse_destruir(nova, musica_destruir);
        return 0;
    }
    player_destruir(*player);                       /* referencias antigas */
    lse_destruir(*biblioteca, musica_destruir);     /* agora e seguro */
    *biblioteca = nova;
    *player = novo;
    return 1;
}

static int demo_m09(void) {
    t_lse *bib = biblioteca_exemplo();
    t_player *p = player_criar();
    if (bib == NULL || p == NULL) { player_destruir(p); lse_destruir(bib, musica_destruir); return 1; }
    int id1 = 1, id2 = 2, id3 = 3;
    t_musica *a = lse_buscar(bib, &id1, comparar_id);   /* referencias da biblioteca */
    t_musica *b = lse_buscar(bib, &id2, comparar_id);
    t_musica *c = lse_buscar(bib, &id3, comparar_id);
    listar("Biblioteca", bib);
    puts("\nSimulacao do enunciado da M09:");
    player_reproduzir(p, a);        situacao("Reproduzir Aquarela", p);
    player_enfileirar(p, b);
    player_enfileirar(p, c);        situacao("Enfileirar B e C", p);
    player_proximo(p);              situacao("Proximo", p);
    player_anterior(p);             situacao("Anterior", p);
    player_proximo(p);              situacao("Proximo", p);
    printf("%-22s resultado=%d (nada mudou)\n", "Avancar", player_avancar(p));
    player_destruir(p);                         /* antes da biblioteca */
    lse_destruir(bib, musica_destruir);
    return 0;
}

static int demo_salvar(const char *caminho) {
    t_lse *bib = biblioteca_exemplo();
    if (bib == NULL) return 1;
    listar("Biblioteca em memoria", bib);
    int ok = biblioteca_salvar(bib, caminho);
    printf("Salvar em '%s': %s\n", caminho, ok ? "OK" : "FALHOU");
    lse_destruir(bib, musica_destruir);
    return ok ? 0 : 1;
}

static int demo_carregar(const char *caminho) {
    /* sessao anterior (vazia) so para mostrar a troca segura */
    t_lse *bib = lse_criar();
    t_player *p = player_criar();
    if (bib == NULL || p == NULL) { player_destruir(p); lse_destruir(bib, musica_destruir); return 1; }
    int ok = substituir(&bib, &p, caminho);
    printf("Carregar '%s': %s\n", caminho, ok ? "OK" : "FALHOU (biblioteca e player antigos preservados)");
    listar("Biblioteca atual", bib);
    if (ok) {
        /* fila e historico nao sao persistidos: o player nasce vazio */
        int id1 = 1;
        t_musica *m = lse_buscar(bib, &id1, comparar_id);
        if (m != NULL) { player_reproduzir(p, m); situacao("Tocando a 1a carregada", p); }
    }
    player_destruir(p);                         /* antes da biblioteca */
    lse_destruir(bib, musica_destruir);
    return ok ? 0 : 1;
}

int main(int argc, char **argv) {
    if (argc == 2 && strcmp(argv[1], "m09") == 0) return demo_m09();
    if (argc == 3 && strcmp(argv[1], "salvar") == 0) return demo_salvar(argv[2]);
    if (argc == 3 && strcmp(argv[1], "carregar") == 0) return demo_carregar(argv[2]);
    fprintf(stderr, "uso: %s m09 | salvar ARQUIVO | carregar ARQUIVO\n", argv[0]);
    return 2;
}
