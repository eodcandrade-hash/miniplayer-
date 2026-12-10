/* Testes aditivos da M03. Executar a partir da raiz com o Makefile incremental. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "lse.h"

/* ---- apoio: registra a ordem de visita ---- */
static void *visitados[16];
static int n_visitados;
static void registrar(void *carga) {
    assert(n_visitados < 16);
    visitados[n_visitados++] = carga;
}
static void zerar_visitas(void) { n_visitados = 0; }

/* ---- apoio: destrutor que conta chamadas e libera cargas do heap ---- */
static int destruicoes;
static void destruir_int(void *carga) {
    destruicoes++;
    free(carga);
}

typedef struct { int id; char titulo[32]; } registro_t; /* semelhante a t_musica */

static void teste_lista_vazia(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_tamanho(l) == 0);
    assert(lse_primeiro(l) == NULL);
    zerar_visitas();
    lse_percorrer(l, registrar);
    assert(n_visitados == 0); /* callback nao e chamado em lista vazia */
    lse_destruir(l, NULL);
}

static void teste_encadeamento_e_percurso(void) {
    int a = 1, b = 2, c = 3;
    t_lse *l = lse_criar();
    assert(l != NULL);

    assert(lse_inserir_inicio(l, &a) == 1);
    assert(lse_tamanho(l) == 1);
    assert(lse_primeiro(l) == &a);
    zerar_visitas();
    lse_percorrer(l, registrar);
    assert(n_visitados == 1 && visitados[0] == &a);

    assert(lse_inserir_inicio(l, &b) == 1);
    assert(lse_inserir_inicio(l, &c) == 1);
    assert(lse_tamanho(l) == 3);
    assert(lse_primeiro(l) == &c);
    zerar_visitas();
    lse_percorrer(l, registrar);
    /* ordem inversa a insercao (insercao na cabeca) */
    assert(n_visitados == 3);
    assert(visitados[0] == &c && visitados[1] == &b && visitados[2] == &a);

    /* argumentos invalidos de lse_percorrer nao fazem nada */
    zerar_visitas();
    lse_percorrer(NULL, registrar);
    lse_percorrer(l, NULL);
    assert(n_visitados == 0);

    lse_destruir(l, NULL); /* nao toca nas cargas (variaveis locais) */
    assert(a == 1 && b == 2 && c == 3);
}

static void teste_carga_generica(void) {
    registro_t r1 = {7, "Um"}, r2 = {8, "Dois"};
    int x = 42;
    t_lse *l = lse_criar();
    assert(l != NULL);
    assert(lse_inserir_inicio(l, &r1) == 1);
    assert(lse_inserir_inicio(l, &r2) == 1);
    assert(lse_primeiro(l) == &r2);
    zerar_visitas();
    lse_percorrer(l, registrar);
    assert(n_visitados == 2 && visitados[0] == &r2 && visitados[1] == &r1);
    lse_destruir(l, NULL);

    /* mesma lista serve para outro tipo de carga (int) */
    l = lse_criar();
    assert(l != NULL);
    assert(lse_inserir_inicio(l, &x) == 1);
    assert(*(int *)lse_primeiro(l) == 42);

    /* carga NULL e permitida na M03: um no ainda e um no */
    assert(lse_inserir_inicio(l, NULL) == 1);
    assert(lse_tamanho(l) == 2);
    assert(lse_primeiro(l) == NULL);
    lse_destruir(l, NULL);
}

static void teste_destruicao_com_callback(void) {
    t_lse *l = lse_criar();
    assert(l != NULL);
    for (int i = 0; i < 3; i++) {
        int *p = malloc(sizeof *p);
        assert(p != NULL);
        *p = i;
        assert(lse_inserir_inicio(l, p) == 1);
    }
    destruicoes = 0;
    lse_destruir(l, destruir_int);
    assert(destruicoes == 3); /* uma chamada por carga */

    /* destruir lista vazia e lista NULL, com e sem callback */
    destruicoes = 0;
    l = lse_criar();
    assert(l != NULL);
    lse_destruir(l, destruir_int);
    assert(destruicoes == 0);
    lse_destruir(NULL, NULL);
    lse_destruir(NULL, destruir_int);
    assert(destruicoes == 0);
}

int main(void) {
    teste_lista_vazia();
    teste_encadeamento_e_percurso();
    teste_carga_generica();
    teste_destruicao_com_callback();
    assert(lse_inserir_inicio(NULL, NULL) == 0);
    assert(lse_tamanho(NULL) == 0);
    assert(lse_primeiro(NULL) == NULL);
    puts("M03: todos os testes passaram.");
    return 0;
}
