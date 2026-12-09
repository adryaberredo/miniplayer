#include "lse.h"
#include <stddef.h>
#include <stdlib.h>
/* Representacao interna: NAO mover para lse.h. */
typedef struct elem {
    void *carga;
    struct elem *prox;
} t_elem;
/* Invariantes (M08):
 *  - vazia: inicio == NULL, fim == NULL, tamanho == 0;
 *  - nao vazia: inicio e fim nao nulos, fim alcancavel a partir de inicio,
 *    fim->prox == NULL e o numero de nos e igual a tamanho;
 *  - um no: inicio == fim. */
struct lse {
    t_elem *inicio;
    t_elem *fim;      /* ultimo no; NULL se a lista estiver vazia */
    int tamanho;
};

/* M02: cria lista vazia. Retorna NULL se malloc falhar.
 * Quem recebe a lista deve liberar com lse_destruir. */
t_lse *lse_criar(void) {
    t_lse *l = malloc(sizeof *l);
    if (l == NULL) return NULL;
    l->inicio = NULL;
    l->fim = NULL;
    l->tamanho = 0;
    return l;
}

/* M02: numero de elementos (0 para lista vazia ou NULL). */
int lse_tamanho(const t_lse *l) {
    if (l == NULL) return 0;
    return l->tamanho;
}

/* M02: carga do primeiro no, sem remove-lo. NULL se vazia. */
void *lse_primeiro(const t_lse *l) {
    if (l == NULL || l->inicio == NULL) return NULL;
    return l->inicio->carga;
}

/* M02: libera os nos e a lista. As cargas so sao liberadas se
 * destruir nao for NULL. */
void lse_destruir(t_lse *l, void (*destruir)(void *)) {
    if (l == NULL) return;
    t_elem *atual = l->inicio;
    while (atual != NULL) {
        t_elem *prox = atual->prox;
        if (destruir != NULL) destruir(atual->carga);
        free(atual);
        atual = prox;
    }
    free(l);
}

/* M03: cria um no isolado (prox == NULL). Funcao interna: a aplicacao
 * nunca ve t_elem. O no guarda o ponteiro da carga; nao copia a carga. */
static t_elem *criar_no(void *carga) {
    t_elem *n = malloc(sizeof *n);
    if (n == NULL) return NULL;
    n->carga = carga;
    n->prox = NULL;
    return n;
}

/* M03: insere no inicio em O(1). Retorna 1 no sucesso; 0 se lista == NULL
 * ou malloc falhar (lista intacta). Carga NULL e permitida. */
int lse_inserir_inicio(t_lse *l, void *carga) {
    if (l == NULL) return 0;
    t_elem *n = criar_no(carga);
    if (n == NULL) return 0;
    n->prox = l->inicio;   /* 1) novo no aponta para o antigo primeiro */
    l->inicio = n;         /* 2) inicio passa a ser o novo no */
    if (l->fim == NULL) l->fim = n;   /* lista estava vazia: o no tambem e o ultimo */
    l->tamanho++;
    return 1;
}

/* M03: visita as cargas do inicio ao fim. Nao faz nada se lista ou
 * callback forem NULL. Nao altera a lista. */
void lse_percorrer(const t_lse *l, t_lse_visitar visitar) {
    if (l == NULL || visitar == NULL) return;
    for (t_elem *atual = l->inicio; atual != NULL; atual = atual->prox) {
        visitar(atual->carga);
    }
}

/* M04/M08: insere no fim em O(1): liga o novo no direto ao ultimo, sem
 * percorrer a lista (antes da M08 era O(n)). Retorna 1 no sucesso; 0 se
 * lista == NULL ou malloc falhar (lista intacta). */
int lse_inserir_fim(t_lse *l, void *carga) {
    if (l == NULL) return 0;
    t_elem *n = criar_no(carga);
    if (n == NULL) return 0;
    if (l->fim == NULL) {
        l->inicio = n;                 /* lista vazia: o no e o primeiro... */
    } else {
        l->fim->prox = n;              /* ...senao entra depois do ultimo */
    }
    l->fim = n;                        /* ...e em ambos os casos e o novo ultimo */
    l->tamanho++;
    return 1;
}

/* M04: remove o primeiro no e devolve a carga (so o no e liberado).
 * NULL se a lista for NULL ou vazia. */
void *lse_remover_inicio(t_lse *l) {
    if (l == NULL || l->inicio == NULL) return NULL;
    t_elem *no = l->inicio;
    void *carga = no->carga;
    l->inicio = no->prox;
    if (l->inicio == NULL) l->fim = NULL;   /* removeu o unico no */
    free(no);
    l->tamanho--;
    return carga;
}

/* M04: devolve a primeira carga com comparar(carga, chave) == 0.
 * NULL se nao achar ou se lista/comparar forem NULL. Nao altera a lista. */
void *lse_buscar(const t_lse *l, const void *chave, t_comparador comparar) {
    if (l == NULL || comparar == NULL) return NULL;
    for (t_elem *atual = l->inicio; atual != NULL; atual = atual->prox) {
        if (comparar(atual->carga, chave) == 0) return atual->carga;
    }
    return NULL;
}

/* M04: remove so o PRIMEIRO no correspondente; libera apenas o no e
 * devolve a carga (quem chamou decide quando liberar a carga).
 * NULL se nao achar ou se lista/comparar forem NULL. */
void *lse_remover(t_lse *l, const void *chave, t_comparador comparar) {
    if (l == NULL || comparar == NULL) return NULL;
    t_elem *anterior = NULL;
    t_elem *atual = l->inicio;
    while (atual != NULL && comparar(atual->carga, chave) != 0) {
        anterior = atual;
        atual = atual->prox;
    }
    if (atual == NULL) return NULL;            /* chave inexistente */
    if (anterior == NULL) l->inicio = atual->prox;   /* removeu a cabeca */
    else anterior->prox = atual->prox;               /* meio ou cauda */
    if (atual == l->fim) l->fim = anterior;          /* removeu o ultimo: fim recua
                                                        (NULL se era o unico no) */
    void *carga = atual->carga;
    free(atual);
    l->tamanho--;
    return carga;
}

/* M05: insere em ordem, mantendo a lista ordenada pelo criterio de comparar.
 * Pre-condicao: a lista ja esta ordenada pelo MESMO criterio (a funcao nao
 * corrige uma lista desordenada). comparar(carga_existente, carga_nova) devolve
 * negativo, zero ou positivo. Avanca enquanto o existente for <= o novo, entao
 * o novo entra DEPOIS dos iguais (estavel: mantem a ordem de chegada).
 * Retorna 1 no sucesso; 0 se lista/comparar forem NULL ou malloc falhar, e
 * nesse caso a lista nao muda (o no e alocado antes de qualquer ligacao).
 * Custo: O(n) no pior caso. Aloca apenas o no; nao copia a carga. */
int lse_inserir_ordenado(t_lse *l, void *carga, t_comparador comparar) {
    if (l == NULL || comparar == NULL) return 0;
    t_elem *novo = criar_no(carga);
    if (novo == NULL) return 0;
    t_elem *anterior = NULL;
    t_elem *atual = l->inicio;
    while (atual != NULL && comparar(atual->carga, carga) <= 0) {
        anterior = atual;
        atual = atual->prox;
    }
    novo->prox = atual;                         /* 1) novo aponta para o seguinte */
    if (anterior == NULL) l->inicio = novo;     /* 2a) entrou na cabeca (ou lista vazia) */
    else anterior->prox = novo;                 /* 2b) entrou no meio ou no fim */
    if (atual == NULL) l->fim = novo;           /* 3) nao ha seguinte: e o novo ultimo
                                                   (inclui empates no fim e lista vazia) */
    l->tamanho++;
    return 1;
}
