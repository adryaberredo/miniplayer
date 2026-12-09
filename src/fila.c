#include "fila.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

/* A fila so guarda uma lista; o encadeamento fica todo na LSE.
 * A frente da fila e o inicio da lista; o fim da fila e o fim da lista. */
struct fila { t_lse *lista; };

/* Cria uma fila vazia. Devolve NULL se faltar memoria, sem deixar nada
 * alocado pela metade. */
t_fila *fila_criar(void) {
    t_fila *f = malloc(sizeof *f);
    if (f == NULL) return NULL;
    f->lista = lse_criar();
    if (f->lista == NULL) {
        free(f);
        return NULL;
    }
    return f;
}

/* Poe a carga no fim da fila. 1 no sucesso; 0 se a fila for NULL ou faltar
 * memoria (fila intacta). Guarda o ponteiro, sem copiar a carga. */
int fila_enfileirar(t_fila *f, void *carga) {
    if (f == NULL) return 0;
    return lse_inserir_fim(f->lista, carga);
}

/* Tira a frente e devolve a carga, sem liberar. NULL se vazia ou NULL. */
void *fila_desenfileirar(t_fila *f) {
    if (f == NULL) return NULL;
    return lse_remover_inicio(f->lista);
}

/* Devolve a carga da frente sem remover. NULL se vazia ou NULL. */
void *fila_frente(const t_fila *f) {
    if (f == NULL) return NULL;
    return lse_primeiro(f->lista);
}

/* Libera a lista e a fila. As cargas restantes so sao liberadas se
 * destruir_carga nao for NULL. Aceita NULL. */
void fila_destruir(t_fila *f, void (*destruir_carga)(void *)) {
    if (f == NULL) return;
    lse_destruir(f->lista, destruir_carga);
    free(f);
}
