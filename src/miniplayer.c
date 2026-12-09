#include "miniplayer.h"
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"
#include <errno.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#define TAM_ENTRADA 256

/* Sessao: a BIBLIOTECA e dona das musicas; o PLAYER so guarda referencias.
 * Regra de troca/saida: o player sempre e destruido antes da biblioteca. */
typedef struct {
    t_lse *biblioteca;
    t_player *player;
    int salvar_ao_sair;   /* 0 se o arquivo existente nao pode ser lido: nao o sobrescrever sem aviso */
} t_sessao;

void miniplayer_exibir_apresentacao(void) {
    printf("MiniPlayer — projeto progressivo ICC002\n");
}

/* ---- entrada ---- */

/* Le uma linha sem o fim de linha. 1 = lida, 0 = fim da entrada.
 * Linha maior que o buffer e truncada e o resto descartado. */
static int ler_linha(FILE *in, char *buf, size_t n) {
    if (fgets(buf, (int)n, in) == NULL) return 0;
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[--len] = '\0';
    } else if (len + 1 == n) {
        int c;
        while ((c = fgetc(in)) != EOF && c != '\n') {}
    }
    if (len > 0 && buf[len - 1] == '\r') buf[len - 1] = '\0';
    return 1;
}

static int ler_texto(FILE *in, FILE *out, const char *rotulo, char *buf, size_t n) {
    fprintf(out, "%s: ", rotulo);
    return ler_linha(in, buf, n);
}

/* Inteiro decimal inteiro (sem lixo), dentro do intervalo de int. */
static int converter_int(const char *s, int *dest) {
    while (*s == ' ' || *s == '\t') s++;
    if (*s == '\0') return 0;
    char *fim;
    errno = 0;
    long v = strtol(s, &fim, 10);
    if (errno == ERANGE || v < INT_MIN || v > INT_MAX) return 0;
    while (*fim == ' ' || *fim == '\t') fim++;
    if (*fim != '\0') return 0;
    *dest = (int)v;
    return 1;
}

/* 1 = numero lido, 0 = invalido, -1 = fim da entrada. */
static int ler_numero(FILE *in, FILE *out, const char *rotulo, int *dest) {
    char buf[TAM_ENTRADA];
    if (!ler_texto(in, out, rotulo, buf, sizeof buf)) return -1;
    if (!converter_int(buf, dest)) {
        fprintf(out, "Valor invalido: informe um numero inteiro.\n");
        return 0;
    }
    return 1;
}

/* Mesmas regras do formato M10: 1 a 79 bytes, sem ';', CR ou LF. */
static int texto_valido(const char *s) {
    size_t n = strlen(s);
    return n >= 1 && n <= 79 && strpbrk(s, ";\r\n") == NULL;
}

/* ---- biblioteca ---- */

static int comparar_id(const void *carga, const void *chave) {
    int a = ((const t_musica *)carga)->id, b = *(const int *)chave;
    return (a > b) - (a < b);   /* sem subtracao: nao estoura com INT_MIN/INT_MAX */
}

static t_musica *buscar_id(const t_sessao *s, int id) {
    return lse_buscar(s->biblioteca, &id, comparar_id);
}

static FILE *saida_listagem;
static int posicao_listagem;
static void mostrar(void *carga) {
    const t_musica *m = carga;
    fprintf(saida_listagem, "  #%d  id=%d  %s - %s (%ds)\n",
            ++posicao_listagem, m->id, m->titulo, m->artista, m->duracao);
}

static void listar(const t_sessao *s, FILE *out) {
    if (lse_tamanho(s->biblioteca) == 0) {
        fprintf(out, "Biblioteca vazia.\n");
        return;
    }
    fprintf(out, "Biblioteca (%d musicas, ordem de cadastro):\n", lse_tamanho(s->biblioteca));
    saida_listagem = out;
    posicao_listagem = 0;
    lse_percorrer(s->biblioteca, mostrar);
}

static void mostrar_musica(FILE *out, const char *rotulo, const t_musica *m) {
    if (m == NULL) fprintf(out, "%s: (nenhuma)\n", rotulo);
    else fprintf(out, "%s: [%d] %s - %s (%ds)\n", rotulo, m->id, m->titulo, m->artista, m->duracao);
}

static void cadastrar(t_sessao *s, FILE *in, FILE *out) {
    int id, duracao, r;
    char titulo[TAM_ENTRADA], artista[TAM_ENTRADA];
    if ((r = ler_numero(in, out, "ID", &id)) <= 0) return;
    if (buscar_id(s, id) != NULL) {
        fprintf(out, "Ja existe musica com o ID %d; cadastro cancelado.\n", id);
        return;
    }
    if (!ler_texto(in, out, "Titulo", titulo, sizeof titulo)) return;
    if (!texto_valido(titulo)) {
        fprintf(out, "Titulo invalido (1 a 79 caracteres, sem ';').\n");
        return;
    }
    if (!ler_texto(in, out, "Artista", artista, sizeof artista)) return;
    if (!texto_valido(artista)) {
        fprintf(out, "Artista invalido (1 a 79 caracteres, sem ';').\n");
        return;
    }
    if ((r = ler_numero(in, out, "Duracao (s)", &duracao)) <= 0) return;
    if (duracao < 0) {
        fprintf(out, "Duracao nao pode ser negativa.\n");
        return;
    }
    t_musica *m = musica_criar(id, titulo, artista, duracao);
    if (m == NULL) {
        fprintf(out, "Sem memoria para criar a musica.\n");
        return;
    }
    if (!lse_inserir_fim(s->biblioteca, m)) {
        musica_destruir(m);   /* ainda nao pertence a lista */
        fprintf(out, "Sem memoria para inserir na biblioteca.\n");
        return;
    }
    fprintf(out, "Musica cadastrada.\n");
}

/* Pede um ID e devolve a musica da biblioteca (referencia, nao copia). NULL se invalido/inexistente. */
static t_musica *pedir_musica(const t_sessao *s, FILE *in, FILE *out) {
    int id;
    if (ler_numero(in, out, "ID", &id) <= 0) return NULL;
    t_musica *m = buscar_id(s, id);
    if (m == NULL) fprintf(out, "Nao existe musica com o ID %d.\n", id);
    return m;
}

/* ---- persistencia e troca de sessao ---- */

/* Carrega a nova biblioteca e cria o novo player ANTES de descartar os atuais.
 * Se qualquer passo falhar, a sessao antiga fica intacta. */
static int substituir(t_sessao *s, const char *caminho) {
    t_lse *nova = biblioteca_carregar(caminho);
    if (nova == NULL) return 0;
    t_player *novo = player_criar();
    if (novo == NULL) {
        lse_destruir(nova, musica_destruir);
        return 0;
    }
    player_destruir(s->player);                     /* referencias antigas primeiro */
    lse_destruir(s->biblioteca, musica_destruir);   /* so entao as musicas */
    s->biblioteca = nova;
    s->player = novo;
    s->salvar_ao_sair = 1;
    return 1;
}

static void destruir_sessao(t_sessao *s) {
    player_destruir(s->player);
    lse_destruir(s->biblioteca, musica_destruir);
    s->player = NULL;
    s->biblioteca = NULL;
}

static void menu(FILE *out) {
    fprintf(out,
        "\n=== MiniPlayer ===\n"
        " 1 Cadastrar musica      2 Listar biblioteca     3 Localizar por ID\n"
        " 4 Selecionar (tocar)    5 Musica atual          6 Enfileirar\n"
        " 7 Ver proxima da fila   8 Tocar proxima (consome a fila)\n"
        " 9 Anterior             10 Avancar\n"
        "11 Salvar               12 Carregar              0 Sair (salva)\n"
        "Opcao: ");
}

/* Salva e informa. 1 = ok. */
static int salvar(const t_sessao *s, const char *caminho, FILE *out) {
    if (biblioteca_salvar(s->biblioteca, caminho)) {
        fprintf(out, "Biblioteca salva em %s (%d musicas).\n", caminho, lse_tamanho(s->biblioteca));
        return 1;
    }
    fprintf(out, "Erro ao salvar em %s; o arquivo anterior nao foi alterado se o erro for de validacao.\n", caminho);
    return 0;
}

int miniplayer_executar(FILE *in, FILE *out, const char *caminho) {
    t_sessao s = {NULL, NULL, 1};
    s.biblioteca = lse_criar();
    s.player = player_criar();
    if (s.biblioteca == NULL || s.player == NULL) {
        fprintf(out, "Sem memoria para iniciar.\n");
        destruir_sessao(&s);
        return 1;
    }

    /* Recupera a sessao anterior, se houver arquivo. Arquivo ilegivel: avisa,
     * comeca vazio e NAO o sobrescreve ao sair sem o usuario pedir. */
    FILE *existe = fopen(caminho, "r");
    if (existe != NULL) {
        fclose(existe);
        if (substituir(&s, caminho)) {
            fprintf(out, "Biblioteca carregada de %s (%d musicas).\n", caminho, lse_tamanho(s.biblioteca));
        } else {
            fprintf(out, "Aviso: %s invalido; iniciando vazio e preservando o arquivo.\n", caminho);
            s.salvar_ao_sair = 0;
        }
    }

    int status = 0;
    char buf[TAM_ENTRADA];
    for (;;) {
        menu(out);
        if (!ler_linha(in, buf, sizeof buf)) {   /* fim da entrada: sai como a opcao 0 */
            fprintf(out, "\n");
            if (s.salvar_ao_sair && !salvar(&s, caminho, out)) status = 1;
            break;
        }
        int op;
        if (!converter_int(buf, &op)) {
            fprintf(out, "Opcao invalida.\n");
            continue;
        }
        t_musica *m;
        switch (op) {
        case 0:
            if (s.salvar_ao_sair && !salvar(&s, caminho, out)) {
                fprintf(out, "Nao foi possivel salvar; volte ao menu para tentar de novo (ou encerre a entrada para sair).\n");
                continue;
            }
            destruir_sessao(&s);
            return 0;
        case 1: cadastrar(&s, in, out); break;
        case 2: listar(&s, out); break;
        case 3:
            if (lse_tamanho(s.biblioteca) == 0) { fprintf(out, "Biblioteca vazia.\n"); break; }
            m = pedir_musica(&s, in, out);
            if (m) mostrar_musica(out, "Encontrada (1a ocorrencia do ID)", m);
            break;
        case 4:
            if (lse_tamanho(s.biblioteca) == 0) { fprintf(out, "Biblioteca vazia.\n"); break; }
            m = pedir_musica(&s, in, out);
            if (m) {
                if (player_reproduzir(s.player, m)) mostrar_musica(out, "Tocando", m);
                else fprintf(out, "Nao foi possivel selecionar (sem memoria).\n");
            }
            break;
        case 5: mostrar_musica(out, "Atual", player_atual(s.player)); break;
        case 6:
            if (lse_tamanho(s.biblioteca) == 0) { fprintf(out, "Biblioteca vazia.\n"); break; }
            m = pedir_musica(&s, in, out);
            if (m) {
                if (player_enfileirar(s.player, m)) fprintf(out, "Enfileirada: %s\n", m->titulo);
                else fprintf(out, "Nao foi possivel enfileirar (sem memoria).\n");
            }
            break;
        case 7: mostrar_musica(out, "Proxima", player_proxima(s.player)); break;
        case 8:
            if (player_proximo(s.player)) mostrar_musica(out, "Tocando", player_atual(s.player));
            else fprintf(out, "Fila vazia (ou sem memoria); nada foi alterado.\n");
            break;
        case 9:
            if (player_anterior(s.player)) mostrar_musica(out, "Tocando", player_atual(s.player));
            else fprintf(out, "Nao ha musica anterior.\n");
            break;
        case 10:
            if (player_avancar(s.player)) mostrar_musica(out, "Tocando", player_atual(s.player));
            else fprintf(out, "Nao ha musica para avancar.\n");
            break;
        case 11:
            if (salvar(&s, caminho, out)) s.salvar_ao_sair = 1;
            break;
        case 12:
            if (substituir(&s, caminho))
                fprintf(out, "Carregada de %s (%d musicas); player reiniciado.\n", caminho, lse_tamanho(s.biblioteca));
            else
                fprintf(out, "Falha ao carregar %s; sessao atual preservada.\n", caminho);
            break;
        default: fprintf(out, "Opcao invalida.\n");
        }
    }
    destruir_sessao(&s);
    return status;
}
