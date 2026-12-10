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

/* Aloca um no isolado (prox == NULL) que apenas referencia a carga.
 * Retorna NULL se a alocacao falhar. */
static t_elem *criar_elem_lse(void *carga) {
    t_elem *novo = malloc(sizeof(t_elem));
    if (novo == NULL) {
        return NULL;
    }
    novo->carga = carga;
    novo->prox = NULL;
    return novo;
}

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

/*  M03: insercao no inicio, percurso e destruicao  */

/* Insere no inicio em O(1). Guarda o ponteiro da carga (nao copia).
 * Retorna 1 no sucesso; 0 se lista == NULL ou faltar memoria.
 * Carga NULL e aceita (decisao da M03). */
int lse_inserir_inicio(t_lse *lista, void *carga) {
    if (lista == NULL) {
        return 0;
    }
    t_elem *novo = criar_elem_lse(carga);
    if (novo == NULL) {
        return 0;
    }
    novo->prox = lista->inicio;
    lista->inicio = novo;
    lista->tamanho++;
    return 1;
}

/* Visita as cargas do inicio ao fim. Nao faz nada se lista ou visitar for NULL.
 * O callback nao deve inserir nem remover nos da lista durante o percurso. */
void lse_percorrer(const t_lse *lista, t_lse_visitar visitar) {
    if (lista == NULL || visitar == NULL) {
        return;
    }
    for (t_elem *cam = lista->inicio; cam != NULL; cam = cam->prox) {
        visitar(cam->carga);
    }
}
