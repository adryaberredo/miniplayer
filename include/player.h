#ifndef PLAYER_H
#define PLAYER_H
#include "musica.h"
/* Representacao opaca: atual, as duas pilhas e a fila ficam em player.c. */
typedef struct player t_player;
t_player *player_criar(void);
int player_reproduzir(t_player *p, t_musica *m);
int player_anterior(t_player *p);
int player_avancar(t_player *p);
t_musica *player_atual(const t_player *p);
void player_destruir(t_player *p);
/* M09: fila de reproducao (FIFO), independente do historico e do avanco. */
int player_enfileirar(t_player *p, t_musica *m);
t_musica *player_proxima(const t_player *p);
int player_proximo(t_player *p);
#endif
