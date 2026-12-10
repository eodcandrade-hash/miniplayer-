#include "lse.h"
#include <stdlib.h>
#include <stddef.h>

/* Representacao interna: NAO mover para lse.h. */
typedef struct elem {
    void *carga;
    struct elem *prox;
} t_elem;

struct lse {
    t_elem *inicio;
    int tamanho;
};

/*  M02: criacao e consultas */

/* Cria lista vazia (inicio == NULL, tamanho == 0). NULL se faltar memoria. */
t_lse *lse_criar(void) {
    t_lse *nova = malloc(sizeof(t_lse));
    if (nova == NULL) {
        return NULL;
    }
    nova->inicio = NULL;
    nova->tamanho = 0;
    return nova;
}

/* Numero de nos. Decisao da dupla: lista NULL conta como 0 elementos. */
int lse_tamanho(const t_lse *lista) {
    if (lista == NULL) {
        return 0;
    }
    return lista->tamanho;
}

/* Carga do primeiro no, ou NULL se a lista for NULL ou estiver vazia.
 * Nao remove nada. */
void *lse_primeiro(const t_lse *lista) {
    if (lista == NULL || lista->inicio == NULL) {
        return NULL;
    }
    return lista->inicio->carga;
}

/* Libera todos os nos e a lista. Se destruir_carga != NULL, chama-a uma vez
 * por no (antes de liberar o no); com NULL, as cargas permanecem intactas.
 * lista == NULL nao faz nada. */
void lse_destruir(t_lse *lista, void (*destruir_carga)(void *)) {
    if (lista == NULL) {
        return;
    }
    t_elem *cam = lista->inicio;
    while (cam != NULL) {
        t_elem *prox = cam->prox; /* guardar antes de liberar o no */
        if (destruir_carga != NULL) {
            destruir_carga(cam->carga);
        }
        free(cam);
        cam = prox;
    }
    free(lista);
}
