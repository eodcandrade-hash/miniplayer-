#ifndef LSE_H
#define LSE_H
/* Representacao opaca: t_elem e campos de t_lse ficam em lse.c. */
typedef struct lse t_lse;

/* Callback de percurso: recebe a carga de cada no, do inicio ao fim. */
typedef void (*t_lse_visitar)(void *carga);

t_lse *lse_criar(void);
int lse_tamanho(const t_lse *lista);
void *lse_primeiro(const t_lse *lista);
int lse_inserir_inicio(t_lse *lista, void *carga);
void lse_percorrer(const t_lse *lista, t_lse_visitar visitar);
void lse_destruir(t_lse *lista, void (*destruir_carga)(void *));
#endif
