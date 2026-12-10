/* Testes incrementais M05 — não acessar campos privados de t_lse/t_elem. */
#include <assert.h>
#include <stdio.h>
#include "lse.h"

static int comparar_int(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

typedef struct { int id; const char *titulo; } musica_t;
static int comparar_musica(const void *a, const void *b) {
    int x = ((const musica_t *)a)->id, y = ((const musica_t *)b)->id;
    return (x > y) - (x < y);
}


/* apoio: guarda a ordem em que a lista e percorrida */
static void *visitados[16];
static int n_visitados;
static void registrar(void *carga) {
    assert(n_visitados < 16);
    visitados[n_visitados++] = carga;
}
static void percorrer(const t_lse *l) {
    n_visitados = 0;
    lse_percorrer(l, registrar);
}

static void teste_vazia_inicio_meio_fim(void) {
    int a=10, b=5, c=20, d=15;
    t_lse *l = lse_criar(); assert(l);
    /* lista vazia */
    assert(lse_inserir_ordenado(l,&a,comparar_int)==1);
    assert(lse_tamanho(l)==1 && lse_primeiro(l)==&a);
    /* no inicio (menor que todos) */
    assert(lse_inserir_ordenado(l,&b,comparar_int)==1);
    assert(lse_tamanho(l)==2 && lse_primeiro(l)==&b);
    /* no fim (maior que todos) */
    assert(lse_inserir_ordenado(l,&c,comparar_int)==1);
    /* no meio */
    assert(lse_inserir_ordenado(l,&d,comparar_int)==1);
    assert(lse_tamanho(l)==4);
    percorrer(l);
    assert(n_visitados==4);
    assert(visitados[0]==&b && visitados[1]==&a && visitados[2]==&d && visitados[3]==&c);
    lse_destruir(l,NULL);
}

static void teste_duplicados_estaveis(void) {
    musica_t a={10,"primeira"}, b={10,"segunda"}, c={5,"menor"}, d={10,"terceira"};
    t_lse *l=lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l,&a,comparar_musica)==1);
    assert(lse_inserir_ordenado(l,&b,comparar_musica)==1);
    assert(lse_inserir_ordenado(l,&c,comparar_musica)==1);
    assert(lse_inserir_ordenado(l,&d,comparar_musica)==1);
    assert(lse_tamanho(l)==4);
    /* menor primeiro; iguais na ordem de chegada: primeira, segunda, terceira */
    percorrer(l);
    assert(n_visitados==4);
    assert(visitados[0]==&c && visitados[1]==&a && visitados[2]==&b && visitados[3]==&d);
    lse_destruir(l,NULL);
}

static void teste_invalido_e_reinsercao(void) {
    int a=1, b=2, c=3;
    /* argumentos invalidos: retorna 0 e nao altera nada */
    assert(lse_inserir_ordenado(NULL,&a,comparar_int)==0);
    t_lse *l = lse_criar(); assert(l);
    assert(lse_inserir_ordenado(l,&a,NULL)==0);
    assert(lse_tamanho(l)==0 && lse_primeiro(l)==NULL);
    assert(lse_inserir_ordenado(l,&b,comparar_int)==1);
    assert(lse_inserir_ordenado(l,&a,NULL)==0);
    assert(lse_tamanho(l)==1 && lse_primeiro(l)==&b);

    /* remocao seguida de reinsercao: volta para a posicao correta */
    assert(lse_inserir_ordenado(l,&a,comparar_int)==1);
    assert(lse_inserir_ordenado(l,&c,comparar_int)==1);
    assert(lse_remover(l,&b,comparar_int)==&b);
    assert(lse_inserir_ordenado(l,&b,comparar_int)==1);
    percorrer(l);
    assert(n_visitados==3);
    assert(visitados[0]==&a && visitados[1]==&b && visitados[2]==&c);

    /* esvaziar e inserir de novo */
    assert(lse_remover_inicio(l)==&a);
    assert(lse_remover_inicio(l)==&b);
    assert(lse_remover_inicio(l)==&c);
    assert(lse_tamanho(l)==0);
    assert(lse_inserir_ordenado(l,&c,comparar_int)==1);
    assert(lse_tamanho(l)==1 && lse_primeiro(l)==&c);
    lse_destruir(l,NULL);
}

int main(void) {
    teste_vazia_inicio_meio_fim();
    teste_duplicados_estaveis();
    teste_invalido_e_reinsercao();
    puts("M05: todos os testes passaram.");
    return 0;
}
