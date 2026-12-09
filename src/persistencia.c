#include "persistencia.h"
#include "musica.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Formato (M10): uma musica por linha, quatro campos separados por ';':
 *   id;titulo;artista;duracao
 * titulo/artista: 1 a 79 bytes, sem ';', CR, LF ou NUL. id e duracao sao int
 * decimais (id pode ser negativo; duracao nao). Sem cabecalho. */
#define TAM_TEXTO_MAX 79
#define TAM_LINHA 256   /* um registro valido ocupa no maximo 184 bytes com CRLF */

/* Verifica um texto (titulo/artista): precisa ter '\0' dentro de cap bytes,
 * 1 a 79 bytes e nenhum ';', CR ou LF. */
static int texto_valido(const char *s, size_t cap) {
    const char *fim = memchr(s, '\0', cap);
    if (fim == NULL) return 0;
    size_t n = (size_t)(fim - s);
    if (n < 1 || n > TAM_TEXTO_MAX) return 0;
    for (size_t i = 0; i < n; i++) {
        if (s[i] == ';' || s[i] == '\r' || s[i] == '\n') return 0;
    }
    return 1;
}

static int musica_valida(const t_musica *m) {
    return m != NULL && m->duracao >= 0 &&
           texto_valido(m->titulo, sizeof m->titulo) &&
           texto_valido(m->artista, sizeof m->artista);
}

/* ------------------------------------------------------------------ */
/* Etapa A - salvar                                                    */
/* lse_percorrer so entrega a carga ao callback; por isso o FILE* e os */
/* indicadores ficam num contexto privado. Reiniciado a cada chamada;  */
/* solucao sequencial: nao e reentrante nem thread-safe.               */
/* ------------------------------------------------------------------ */
static struct {
    FILE *arq;
    int erro;       /* alguma escrita falhou */
    int invalido;   /* algum registro nao pode ser gravado */
} ctx;

static void visitar_validar(void *carga) {
    if (!musica_valida(carga)) ctx.invalido = 1;
}

static void visitar_gravar(void *carga) {
    const t_musica *m = carga;
    if (ctx.erro) return;
    if (fprintf(ctx.arq, "%d;%s;%s;%d\n", m->id, m->titulo, m->artista,
                m->duracao) < 0) {
        ctx.erro = 1;
    }
}

int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') return 0;

    /* 1) valida tudo antes de abrir com "w" (que apagaria o arquivo antigo) */
    ctx.arq = NULL;
    ctx.erro = 0;
    ctx.invalido = 0;
    lse_percorrer(biblioteca, visitar_validar);
    if (ctx.invalido) return 0;

    /* 2) grava, conferindo cada escrita e o fechamento */
    FILE *f = fopen(caminho, "w");
    if (f == NULL) return 0;
    ctx.arq = f;
    ctx.erro = 0;
    lse_percorrer(biblioteca, visitar_gravar);
    int ok = !ctx.erro;
    if (ferror(f)) ok = 0;
    if (fclose(f) != 0) ok = 0;
    ctx.arq = NULL;
    return ok;
}

/* ------------------------------------------------------------------ */
/* Etapa B - carregar                                                  */
/* ------------------------------------------------------------------ */

/* Le uma linha com fgetc, contando bytes (assim detecta NUL embutido e
 * excesso). Devolve 1 (linha em buf, sem LF e sem o CR de um CRLF),
 * 0 (fim do arquivo sem nenhum byte pendente) ou -1 (linha longa, NUL
 * embutido ou erro de leitura). A ultima linha pode nao ter quebra. */
static int ler_linha(FILE *f, char *buf, size_t cap) {
    size_t n = 0;
    int c;
    int terminada = 0;
    while ((c = fgetc(f)) != EOF) {
        if (c == '\n') { terminada = 1; break; }
        if (c == '\0') return -1;
        if (n + 1 >= cap) return -1;       /* reserva espaco para o '\0' */
        buf[n++] = (char)c;
    }
    if (c == EOF && ferror(f)) return -1;
    if (c == EOF && n == 0) return 0;
    if (terminada && n > 0 && buf[n - 1] == '\r') n--;   /* CRLF */
    buf[n] = '\0';
    return 1;
}

/* Inteiro decimal com sinal opcional, sem espacos, consumindo a string toda
 * e dentro do intervalo de int. */
static int parse_int(const char *s, int *saida) {
    if (!(s[0] == '+' || s[0] == '-' || (s[0] >= '0' && s[0] <= '9'))) return 0;
    char *fim;
    errno = 0;
    long v = strtol(s, &fim, 10);
    if (fim == s || *fim != '\0' || errno == ERANGE) return 0;
#if LONG_MAX > INT_MAX
    if (v < INT_MIN || v > INT_MAX) return 0;
#endif
    *saida = (int)v;
    return 1;
}

/* Separa a linha (modificando-a) em exatamente 4 campos, sem perder campos
 * vazios, e valida cada um. 1 se o registro for valido. */
static int parse_registro(char *linha, int *id, const char **titulo,
                          const char **artista, int *duracao) {
    char *campo[4];
    int nc = 1;
    campo[0] = linha;
    for (char *p = linha; *p != '\0'; p++) {
        if (*p == ';') {
            if (nc == 4) return 0;          /* campo extra */
            *p = '\0';
            campo[nc++] = p + 1;
        }
    }
    if (nc != 4) return 0;                  /* campo ausente */
    if (!parse_int(campo[0], id)) return 0;
    if (!parse_int(campo[3], duracao) || *duracao < 0) return 0;
    if (!texto_valido(campo[1], strlen(campo[1]) + 1)) return 0;
    if (!texto_valido(campo[2], strlen(campo[2]) + 1)) return 0;
    *titulo = campo[1];
    *artista = campo[2];
    return 1;
}

t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') return NULL;
    FILE *f = fopen(caminho, "rb");
    if (f == NULL) return NULL;

    t_lse *lista = lse_criar();
    int ok = (lista != NULL);
    char linha[TAM_LINHA];
    while (ok) {
        int r = ler_linha(f, linha, sizeof linha);
        if (r == 0) break;                  /* fim normal */
        if (r < 0) { ok = 0; break; }
        int id, duracao;
        const char *titulo, *artista;
        if (!parse_registro(linha, &id, &titulo, &artista, &duracao)) {
            ok = 0;
            break;
        }
        t_musica *m = musica_criar(id, titulo, artista, duracao);
        if (m == NULL) { ok = 0; break; }
        if (!lse_inserir_fim(lista, m)) {   /* ainda nao esta na lista */
            musica_destruir(m);
            ok = 0;
            break;
        }
    }
    if (ok && ferror(f)) ok = 0;
    if (fclose(f) != 0) ok = 0;
    if (!ok) {                              /* limpeza: lista parcial + musicas */
        lse_destruir(lista, musica_destruir);
        return NULL;
    }
    return lista;
}
