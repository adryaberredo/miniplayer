#include "pilha.h"
#include "lse.h"
#include <stddef.h>
#include <stdlib.h>

/* A pilha so guarda uma lista; toda a logica de encadeamento fica na LSE.
 * O topo da pilha e o inicio da lista. */
struct pilha { t_lse *lista; };

/* Cria uma pilha vazia. Devolve NULL se faltar memoria, sem deixar nada
 * alocado pela metade. */
t_pilha *pilha_criar(void) {
    t_pilha *p = malloc(sizeof *p);
    if (p == NULL) return NULL;
    p->lista = lse_criar();
    if (p->lista == NULL) {
        free(p);
        return NULL;
    }
    return p;
}

/* Poe a carga no topo. Devolve 1 se deu certo e 0 se a pilha for NULL ou
 * faltar memoria (nesse caso a pilha continua como estava). A pilha guarda
 * o ponteiro, sem copiar a carga. */
int pilha_empilhar(t_pilha *p, void *carga) {
    if (p == NULL) return 0;
    return lse_inserir_inicio(p->lista, carga);
}

/* Tira o topo e devolve a carga, sem liberar. Devolve NULL se a pilha
 * estiver vazia ou for NULL. */
void *pilha_desempilhar(t_pilha *p) {
    if (p == NULL) return NULL;
    return lse_remover_inicio(p->lista);
}

/* Devolve a carga do topo sem remover. NULL se vazia ou NULL. */
void *pilha_topo(const t_pilha *p) {
    if (p == NULL) return NULL;
    return lse_primeiro(p->lista);
}

/* Libera a lista e a pilha. As cargas so sao liberadas se destruir_carga
 * nao for NULL; com NULL elas continuam pertencendo a quem as criou. */
void pilha_destruir(t_pilha *p, void (*destruir_carga)(void *)) {
    if (p == NULL) return;
    lse_destruir(p->lista, destruir_carga);
    free(p);
}
