#include "player.h"
#include "pilha.h"
#include "fila.h"
#include <stddef.h>
#include <stdlib.h>

/* Controlador de navegacao. Compoe duas pilhas independentes (M06) e so usa
 * a interface publica de pilha.h: nenhum no ou lista interna e acessado.
 *
 * Invariantes:
 *  - as pilhas e a fila nunca guardam NULL;
 *  - se atual == NULL, as duas pilhas estao vazias (so existe historico
 *    depois da primeira reproducao);
 *  - as musicas pertencem a quem chama; o player so guarda ponteiros. */
struct player {
    t_musica *atual;
    t_pilha *historico;   /* topo = musica tocada imediatamente antes */
    t_pilha *avanco;      /* topo = musica a que "avancar" retorna */
    t_fila *fila;         /* M09: frente = proxima a tocar; sem consumo por anterior/avancar */
};

/* Cria o controlador sem musica atual, com as pilhas e a fila vazias. Devolve NULL
 * se faltar memoria, liberando o que ja tinha sido alocado. */
t_player *player_criar(void) {
    t_player *p = malloc(sizeof *p);
    if (p == NULL) return NULL;
    p->atual = NULL;
    p->historico = pilha_criar();
    if (p->historico == NULL) {
        free(p);
        return NULL;
    }
    p->avanco = pilha_criar();
    if (p->avanco == NULL) {
        pilha_destruir(p->historico, NULL);
        free(p);
        return NULL;
    }
    p->fila = fila_criar();
    if (p->fila == NULL) {
        pilha_destruir(p->avanco, NULL);
        pilha_destruir(p->historico, NULL);
        free(p);
        return NULL;
    }
    return p;
}

/* Esvazia a pilha sem liberar as cargas (as musicas nao sao do player).
 * Custo O(k), k = tamanho da pilha. */
static void esvaziar(t_pilha *pilha) {
    while (pilha_topo(pilha) != NULL) pilha_desempilhar(pilha);
}

/* Seleciona a musica m. 1 no sucesso, 0 se p/m forem NULL ou faltar memoria
 * (estado intacto). A mesma referencia da atual e sucesso sem alteracao
 * (o avanco e preservado). Senao, empilha a atual no historico (a primeira
 * reproducao nao empilha NULL), seleciona a nova e esvazia o avanco: O(k). */
int player_reproduzir(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) return 0;
    if (p->atual == m) return 1;
    if (p->atual != NULL) {
        /* empilha primeiro: se falhar, nada mudou */
        if (!pilha_empilhar(p->historico, p->atual)) return 0;
    }
    p->atual = m;
    esvaziar(p->avanco);
    return 1;
}

/* Volta para a musica anterior. 0 se p for NULL ou o historico estiver
 * vazio. Ordem das operacoes: consulta o topo, empilha a atual no avanco e
 * so entao remove o topo do historico; se empilhar falhar, nada mudou. O(1). */
int player_anterior(t_player *p) {
    if (p == NULL) return 0;
    t_musica *anterior = pilha_topo(p->historico);
    if (anterior == NULL) return 0;
    if (!pilha_empilhar(p->avanco, p->atual)) return 0;
    pilha_desempilhar(p->historico);
    p->atual = anterior;
    return 1;
}

/* Simetrica de player_anterior: origem = avanco, destino = historico. O(1). */
int player_avancar(t_player *p) {
    if (p == NULL) return 0;
    t_musica *proxima = pilha_topo(p->avanco);
    if (proxima == NULL) return 0;
    if (!pilha_empilhar(p->historico, p->atual)) return 0;
    pilha_desempilhar(p->avanco);
    p->atual = proxima;
    return 1;
}

/* Musica atual; NULL se nao houver ou p for NULL. */
t_musica *player_atual(const t_player *p) {
    if (p == NULL) return NULL;
    return p->atual;
}

/* M09: poe a referencia no fim da fila. 1 no sucesso; 0 se p ou m forem NULL
 * ou faltar memoria (fila intacta). Nao muda a atual nem as pilhas.
 * Duplicatas sao permitidas. O(1). */
int player_enfileirar(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) return 0;
    return fila_enfileirar(p->fila, m);
}

/* M09: consulta a frente da fila sem retirar. NULL se vazia ou p NULL. O(1). */
t_musica *player_proxima(const t_player *p) {
    if (p == NULL) return NULL;
    return fila_frente(p->fila);
}

/* M09: toca a frente da fila e retira exatamente uma entrada. 1 no sucesso;
 * 0 se p for NULL ou a fila estiver vazia (nada muda).
 * Ordem das operacoes: (1) CONSULTA a frente sem retirar; (2) chama
 * player_reproduzir, que e a unica etapa que pode falhar (empilhar o
 * historico) e, se falhar, deixa o estado como estava; (3) so entao retira a
 * frente, o que nao aloca e nao pode falhar. Assim, uma falha preserva a
 * fila, a atual e as pilhas. Se a frente ja for a atual, player_reproduzir
 * devolve 1 sem mexer em historico/avanco e a entrada e apenas consumida.
 * Custo O(k+1), k = tamanho do avanco quando a musica muda. */
int player_proximo(t_player *p) {
    if (p == NULL) return 0;
    t_musica *frente = fila_frente(p->fila);
    if (frente == NULL) return 0;
    if (!player_reproduzir(p, frente)) return 0;
    fila_desenfileirar(p->fila);
    return 1;
}

/* Libera pilhas, fila e controlador; nunca libera as musicas. Aceita NULL. */
void player_destruir(t_player *p) {
    if (p == NULL) return;
    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    fila_destruir(p->fila, NULL);
    free(p);
}
