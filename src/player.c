#include "player.h"
#include "pilha.h"
#include "fila.h"
#include <stdlib.h>
#include <stddef.h>

/* Como funciona: duas pilhas e uma fila, todas independentes.
 *   historico - musicas ja tocadas (o topo e a mais recente);
 *   avanco    - musicas "desfeitas" por player_anterior (o topo e a proxima);
 *   fila      - proximas musicas escolhidas (a frente toca primeiro).
 * As pilhas e a fila guardam apenas ponteiros para musicas. */
struct player {
    t_musica *atual;
    t_pilha *historico;
    t_pilha *avanco;
    t_fila *fila;
};

/* Funcao auxiliar (privada): move a musica atual para a pilha "destino" e
 * passa a tocar o topo da pilha "origem". Usada por anterior e avancar.
 * Retorna 0 sem alterar nada se a origem estiver vazia ou se empilhar falhar.
 * Ordem segura: consulta o topo, empilha a atual e so entao remove da origem. */
static int transferir(t_player *p, t_pilha *origem, t_pilha *destino) {
    t_musica *proxima = pilha_topo(origem);
    if (proxima == NULL) {
        return 0;
    }
    if (pilha_empilhar(destino, p->atual) == 0) {
        return 0; /* falhou: estado anterior continua intacto */
    }
    pilha_desempilhar(origem);
    p->atual = proxima;
    return 1;
}

/* M07: historico e navegacao */

/* cria um player sem musica atual e com as duas pilhas e a fila vazias.
 * retorna o player; NULL se faltar memoria (libera o que ja alocou). */
t_player *player_criar(void) {
    t_player *p = malloc(sizeof(t_player));
    if (p == NULL) {
        return NULL;
    }
    p->atual = NULL;
    p->historico = pilha_criar();
    p->avanco = pilha_criar();
    p->fila = fila_criar();
    if (p->historico == NULL || p->avanco == NULL || p->fila == NULL) {
        pilha_destruir(p->historico, NULL); /* NULL e aceito */
        pilha_destruir(p->avanco, NULL);
        fila_destruir(p->fila, NULL);
        free(p);
        return NULL;
    }
    return p;
}

/* passa a tocar a musica m. A que estava tocando vai para o
 * historico, e o avanco e esvaziado (nova "ramificacao").*/
int player_reproduzir(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) {
        return 0;
    }
    if (m == p->atual) {
        return 1;
    }
    if (p->atual != NULL && pilha_empilhar(p->historico, p->atual) == 0) {
        return 0;
    }
    p->atual = m;
    while (pilha_desempilhar(p->avanco) != NULL) {
        /* esvazia o avanco; as musicas nao sao liberadas */
    }
    return 1;
}

/* volta para a musica anterior. A atual vai para o avanco e o topo
 * do historico passa a ser a atual.
 * Retorna 1 se voltou; 0 se p for NULL ou o historico estiver vazio. */
int player_anterior(t_player *p) {
    if (p == NULL) {
        return 0;
    }
    return transferir(p, p->historico, p->avanco);
}

/* operacao simetrica a anterior - refaz o que player_anterior
 * desfez. A atual vai para o historico e o topo do avanco toca.
 * Retorna 1 se avancou; 0 se p for NULL ou o avanco estiver vazio. */
int player_avancar(t_player *p) {
    if (p == NULL) {
        return 0;
    }
    return transferir(p, p->avanco, p->historico);
}

/* consulta a musica que esta tocando (nao altera nada).
 * Retorna a musica; NULL se nao houver nenhuma ou se p for NULL. */
t_musica *player_atual(const t_player *p) {
    if (p == NULL) {
        return NULL;
    }
    return p->atual;
}

/* libera as duas pilhas, a fila e o player. NUNCA libera as musicas
 * (quem as criou e dono delas), se  p == NULL nao faz nada. */
void player_destruir(t_player *p) {
    if (p == NULL) {
        return;
    }
    pilha_destruir(p->historico, NULL);
    pilha_destruir(p->avanco, NULL);
    fila_destruir(p->fila, NULL);
    free(p);
}

/* ===== M09: fila de reproducao ===== */

/* Poe a musica no FINAL da fila. Retorna 1 se deu certo, 0 se algo for NULL. */
int player_enfileirar(t_player *p, t_musica *m) {
    if (p == NULL || m == NULL) {
        return 0;
    }
    return fila_enfileirar(p->fila, m);
}

/* So ESPIA a primeira da fila, sem retirar. NULL se a fila estiver vazia. */
t_musica *player_proxima(const t_player *p) {
    if (p == NULL) {
        return NULL;
    }
    return fila_frente(p->fila);
}

/* Toca a primeira da fila e a retira da fila.
 * Ordem: 1) espia, 2) toca, 3) so entao retira (se tocar falhar, a fila nao muda).
 * Retorna 1 se tocou, 0 se a fila estiver vazia ou a reproducao falhar. */
int player_proximo(t_player *p) {
    if (p == NULL) {
        return 0;
    }
    t_musica *frente = fila_frente(p->fila);
    if (frente == NULL || player_reproduzir(p, frente) == 0) {
        return 0;
    }
    fila_desenfileirar(p->fila);
    return 1;
}
