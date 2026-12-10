#include "musica.h"
#include <stdlib.h>
#include <stddef.h>
#include <string.h>

/* Copia origem para destino (tamanho n) truncando se preciso e sempre
 * terminando com '\0'. */
static void copiar_texto(char *destino, size_t n, const char *origem) {
    strncpy(destino, origem, n - 1);
    destino[n - 1] = '\0';
}

/* M01: aloca e preenche uma musica. Os textos sao COPIADOS (truncados em 79
 * caracteres). Retorna NULL se titulo/artista forem NULL, se duracao < 0 ou
 * se faltar memoria. Quem chama e dono do ponteiro (liberar com musica_destruir). */
t_musica *musica_criar(int id, const char *titulo, const char *artista, int duracao) {
    if (titulo == NULL || artista == NULL || duracao < 0) {
        return NULL;
    }
    t_musica *m = malloc(sizeof(t_musica));
    if (m == NULL) {
        return NULL;
    }
    m->id = id;
    copiar_texto(m->titulo, sizeof m->titulo, titulo);
    copiar_texto(m->artista, sizeof m->artista, artista);
    m->duracao = duracao;
    return m;
}

/* Libera uma musica. Assinatura void * para servir de callback de
 * lse_destruir. Aceita NULL. */
void musica_destruir(void *carga) {
    free(carga);
}
