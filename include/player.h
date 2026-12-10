#ifndef PLAYER_H
#define PLAYER_H
#include "musica.h"

/* Controlador de reproducao: guarda a musica atual, permite voltar e avancar
 * e mantem uma fila de proximas musicas.
 * Representacao opaca (definida em player.c). O player so GUARDA REFERENCIAS
 * para as musicas; quem as criou (a biblioteca) e quem deve liberar. */
typedef struct player t_player;

t_player *player_criar(void);
int player_reproduzir(t_player *p, t_musica *m);
int player_anterior(t_player *p);
int player_avancar(t_player *p);
t_musica *player_atual(const t_player *p);
void player_destruir(t_player *p);

/* Fila de reproducao */
int player_enfileirar(t_player *p, t_musica *m);
t_musica *player_proxima(const t_player *p);
int player_proximo(t_player *p);
#endif
