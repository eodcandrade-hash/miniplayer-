#ifndef LSE_H
#define LSE_H
/* Representacao opaca: t_elem e campos de t_lse ficam em lse.c. */
typedef struct lse t_lse;

t_lse *lse_criar(void);
int lse_tamanho(const t_lse *lista);
void *lse_primeiro(const t_lse *lista);
void lse_destruir(t_lse *lista, void (*destruir_carga)(void *));
#endif
