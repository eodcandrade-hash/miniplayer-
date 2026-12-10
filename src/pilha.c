#include "pilha.h"
#include "lse.h"
#include <stdlib.h>
#include <stddef.h>

/* A pilha NAO tem encadeamento proprio: ela e uma LSE usada com a regra LIFO
 * (o ultimo a entrar e o primeiro a sair). O TOPO da pilha e o INICIO da lista. */
struct pilha {
    t_lse *lista;
};

/* M06: pilha (LIFO) por composicao com a lse */

/* cria uma pilha vazia (aloca a pilha e a lista que ela usa).*/
t_pilha *pilha_criar(void) {
    t_pilha *p = malloc(sizeof(t_pilha));
    if (p == NULL) {
        return NULL;
    }
    p->lista = lse_criar();
    if (p->lista == NULL) { /* falha parcial: libera o que ja foi alocado */
        free(p);
        return NULL;
    }
    return p;
}

/* coloca a carga no topo da pilha (guarda o ponteiro, sem copiar).*/
int pilha_empilhar(t_pilha *pilha, void *carga) {
    if (pilha == NULL) {
        return 0;
    }
    return lse_inserir_inicio(pilha->lista, carga);
}

/* tira o elemento do topo e devolve a sua carga (NAO a libera).*/
void *pilha_desempilhar(t_pilha *pilha) {
    if (pilha == NULL) {
        return NULL;
    }
    return lse_remover_inicio(pilha->lista);
}

/* apenas consulta a carga do topo, sem remover. */
void *pilha_topo(const t_pilha *pilha) {
    if (pilha == NULL) {
        return NULL;
    }
    return lse_primeiro(pilha->lista);
}

/* libera todos os elementos e a propria pilha. */
void pilha_destruir(t_pilha *pilha, void (*destruir_carga)(void *)) {
    if (pilha == NULL) {
        return;
    }
    lse_destruir(pilha->lista, destruir_carga);
    free(pilha);
}
