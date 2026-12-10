#include "fila.h"
#include "lse.h"
#include <stdlib.h>
#include <stddef.h>

/* A fila NAO tem encadeamento proprio: ela e uma LSE usada com a regra FIFO
 * (o primeiro a entrar e o primeiro a sair). Entra pelo FIM da lista e sai
 * pelo INICIO. */
struct fila {
    t_lse *lista;
};

/* M08: fila (FIFO) por composicao com a lse */

/* cria uma fila vazia (aloca a fila e a lista que ela usa)
 * retorna a fila; NULL se faltar memoria (sem deixar nada alocado).*/
t_fila *fila_criar(void) {
    t_fila *f = malloc(sizeof(t_fila));
    if (f == NULL) {
        return NULL;
    }
    f->lista = lse_criar();
    if (f->lista == NULL) { /* falha parcial: libera o que ja foi alocado */
        free(f);
        return NULL;
    }
    return f;
}

/* coloca a carga no final da fila (guarda o ponteiro, sem copiar).
 * delega para lse_inserir_fim. */
int fila_enfileirar(t_fila *fila, void *carga) {
    if (fila == NULL) {
        return 0;
    }
    return lse_inserir_fim(fila->lista, carga);
}

/* tira o elemento da frente e devolve a sua carga (NAO a libera).
 * delega para lse_remover_inicio. */
void *fila_desenfileirar(t_fila *fila) {
    if (fila == NULL) {
        return NULL;
    }
    return lse_remover_inicio(fila->lista);
}

/* apenas consulta a carga da frente, sem remover.
 * delega para lse_primeiro. */
void *fila_frente(const t_fila *fila) {
    if (fila == NULL) {
        return NULL;
    }
    return lse_primeiro(fila->lista);
}

/* libera todos os elementos e a propria fila.*/
void fila_destruir(t_fila *fila, void (*destruir_carga)(void *)) {
    if (fila == NULL) {
        return;
    }
    lse_destruir(fila->lista, destruir_carga);
    free(fila);
}
