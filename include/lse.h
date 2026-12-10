#ifndef LSE_H
#define LSE_H
/* Representacao opaca: t_elem e campos de t_lse ficam em lse.c. */
typedef struct lse t_lse;

/* Funcao de comparacao fornecida por quem usa a lista.
 * Ordem dos argumentos: (carga, chave). Retorna 0 se a carga corresponde a
 * chave; negativo ou positivo caso contrario. Nao pode alterar os argumentos.
 * Em lse_inserir_ordenado o 2o argumento tambem e uma carga (a nova). */
typedef int (*t_lse_comparador)(const void *carga, const void *chave);

/* Callback de percurso: recebe a carga de cada no, do inicio ao fim. */
typedef void (*t_lse_visitar)(void *carga);

t_lse *lse_criar(void);
int lse_tamanho(const t_lse *lista);
void *lse_primeiro(const t_lse *lista);
int lse_inserir_inicio(t_lse *lista, void *carga);
int lse_inserir_fim(t_lse *lista, void *carga);
void *lse_remover_inicio(t_lse *lista);
void *lse_buscar(const t_lse *lista, const void *chave, t_lse_comparador comparar);
void *lse_remover(t_lse *lista, const void *chave, t_lse_comparador comparar);
int lse_inserir_ordenado(t_lse *lista, void *carga, t_lse_comparador comparar);
void lse_percorrer(const t_lse *lista, t_lse_visitar visitar);
void lse_destruir(t_lse *lista, void (*destruir_carga)(void *));
#endif
