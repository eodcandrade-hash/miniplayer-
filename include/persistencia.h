#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H
#include "lse.h"

/* Persistencia da biblioteca de musicas em arquivo de texto.
 * Formato: uma musica por linha, na ordem da lista, com 4 campos separados
 * por ';'  ->  id;titulo;artista;duracao   (ex.: 1;Aquarela;Toquinho;240). */

/* Grava a biblioteca no arquivo. Retorna 1 se tudo foi gravado e o arquivo
 * foi fechado sem erro; 0 em qualquer erro. Nao altera a biblioteca. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho);

/* Le o arquivo e devolve uma NOVA lista, dona das musicas (liberar com
 * lse_destruir(lista, musica_destruir)). Retorna NULL em qualquer erro. */
t_lse *biblioteca_carregar(const char *caminho);
#endif
