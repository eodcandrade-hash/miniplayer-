#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "musica.h"
int main(void) {
    t_musica *m = musica_criar(1, "Teste", "Artista", 180);
    assert(m != NULL); /* Falha ate M01 ser implementada. */
    assert(m->id == 1 && strcmp(m->titulo, "Teste") == 0);
    assert(m->duracao == 180);
    assert(strcmp(m->artista, "Artista") == 0);
    musica_destruir(m);

    /* Casos adicionais (M01): copia de strings, truncamento e entradas invalidas */
    char original[] = "Original";
    m = musica_criar(2, original, "Outro", 0);
    assert(m != NULL && m->duracao == 0);
    original[0] = 'X'; /* a musica tem copia propria do titulo */
    assert(strcmp(m->titulo, "Original") == 0);
    musica_destruir(m);

    char longo[200];
    memset(longo, 'a', sizeof longo - 1);
    longo[sizeof longo - 1] = '\0';
    m = musica_criar(3, longo, longo, 10);
    assert(m != NULL);
    assert(strlen(m->titulo) == sizeof m->titulo - 1); /* truncado e terminado */
    assert(strlen(m->artista) == sizeof m->artista - 1);
    musica_destruir(m);

    assert(musica_criar(4, NULL, "A", 10) == NULL);
    assert(musica_criar(4, "T", NULL, 10) == NULL);
    assert(musica_criar(4, "T", "A", -1) == NULL);
    musica_destruir(NULL); /* seguro */
    puts("test_musica: OK");
    return 0;
}
