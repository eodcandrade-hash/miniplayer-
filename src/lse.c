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
    t_elem *fim;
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
    nova->fim = NULL;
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
    if (lista->inicio == NULL) {
        lista->fim = novo; /* o unico no tambem e o ultimo */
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

/* M04: insercao no fim, busca e remocao  */

/* Insere no fim da lista. Retorna 1 no sucesso; 0 se lista == NULL ou faltar
 * memoria (lista inalterada).
 * Custo: O(1) - usa o ponteiro "fim" (M08), sem percorrer a lista. */
int lse_inserir_fim(t_lse *lista, void *carga) {
    if (lista == NULL) {
        return 0;
    }
    t_elem *novo = criar_elem_lse(carga);
    if (novo == NULL) {
        return 0;
    }
    if (lista->inicio == NULL) {
        lista->inicio = novo; /* lista vazia: o novo no e o primeiro... */
    } else {
        lista->fim->prox = novo; /* liga o novo no depois do ultimo */
    }
    lista->fim = novo; /* ...e sempre passa a ser o ultimo */
    lista->tamanho++;
    return 1;
}

/* Remove o primeiro no e devolve sua carga; libera so o no.
 * NULL se a lista for NULL ou estiver vazia. */
void *lse_remover_inicio(t_lse *lista) {
    if (lista == NULL || lista->inicio == NULL) {
        return NULL;
    }
    t_elem *prim = lista->inicio;
    void *carga = prim->carga;
    lista->inicio = prim->prox;
    if (lista->inicio == NULL) {
        lista->fim = NULL; /* removeu o unico no: lista ficou vazia */
    }
    free(prim);
    lista->tamanho--;
    return carga;
}

/* Primeira carga com comparar(carga, chave) == 0, ou NULL se nao achar
 * ou se lista/comparar for NULL. Nao modifica a lista. */
void *lse_buscar(const t_lse *lista, const void *chave, t_lse_comparador comparar) {
    if (lista == NULL || comparar == NULL) {
        return NULL;
    }
    for (t_elem *cam = lista->inicio; cam != NULL; cam = cam->prox) {
        if (comparar(cam->carga, chave) == 0) {
            return cam->carga;
        }
    }
    return NULL;
}

/* Remove so o primeiro no correspondente, religa a cadeia, decrementa tamanho,
 * libera apenas o no e devolve a carga. NULL se nao achar ou argumento invalido. */
void *lse_remover(t_lse *lista, const void *chave, t_lse_comparador comparar) {
    if (lista == NULL || comparar == NULL) {
        return NULL;
    }
    t_elem *ant = NULL;
    t_elem *cam = lista->inicio;
    while (cam != NULL && comparar(cam->carga, chave) != 0) {
        ant = cam;
        cam = cam->prox;
    }
    if (cam == NULL) {
        return NULL;
    }
    if (ant == NULL) {
        lista->inicio = cam->prox; /* removendo o primeiro no */
    } else {
        ant->prox = cam->prox;
    }
    if (cam == lista->fim) {
        lista->fim = ant; /* removeu o ultimo; ant e NULL se era o unico */
    }
    void *carga = cam->carga;
    free(cam);
    lista->tamanho--;
    return carga;
}


/* M05: insercao ordenada */

/* insere a carga no lugar certo de uma lista que JA esta ordenada
 * sem precisar reordenar a lista inteira.
 * retorna 1 se inseriu; 0 se lista/comparar forem NULL ou faltar memoria */

int lse_inserir_ordenado(t_lse *lista, void *carga, t_lse_comparador comparar) {
   if (lista == NULL || comparar == NULL) {
       return 0;
   }
   t_elem *novo = criar_elem_lse(carga);
   if (novo == NULL) {
       return 0;
   }
   /* avanca enquanto o no atual for menor ou igual a carga nova */
   t_elem *ant = NULL;
   t_elem *atual = lista->inicio;
   while (atual != NULL && comparar(atual->carga, carga) <= 0) {
       ant = atual;
       atual = atual->prox;
   }
   /* liga: ant -> novo -> atual */
   novo->prox = atual;
   if (ant == NULL) {
       lista->inicio = novo; /* entra no inicio (ou lista vazia) */
   } else {
       ant->prox = novo;
   }
   if (atual == NULL) {
       lista->fim = novo; /* entrou depois de todos: e o novo ultimo */
   }
   lista->tamanho++;
   return 1;
}
