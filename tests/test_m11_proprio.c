/* Teste PROPRIO da M11 (casos limite que o teste do professor nao cobre).
 * Verifica pelas APIs:
 *  1. IDs duplicados: salvar/carregar mantem ordem e duplicatas; a busca
 *     devolve a PRIMEIRA ocorrencia.
 *  2. Limites: id 0, duracao 0 e titulo/artista com 79 caracteres.
 *  3. Fila com a MESMA musica varias vezes: cada ocorrencia e consumida.
 *  4. Arquivo invalido: biblioteca_carregar falha e a sessao (biblioteca +
 *     player) continua intacta.
 *  5. Salvar em caminho impossivel falha sem alterar a biblioteca.
 *  6. Troca de sessao na ordem segura (player antes da biblioteca). */
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"
#ifdef NDEBUG
#error Testes exigem asserts ativos
#endif

static int comparar_id(const void *carga, const void *chave) {
    const t_musica *m = carga;
    int id = *(const int *)chave;
    return (m->id > id) - (m->id < id);
}

static t_musica *nova(t_lse *l, int id, const char *t, const char *a, int d) {
    t_musica *m = musica_criar(id, t, a, d);
    assert(m && lse_inserir_fim(l, m));
    return m;
}

static void escrever(const char *caminho, const char *texto) {
    FILE *f = fopen(caminho, "w");
    assert(f);
    fputs(texto, f);
    fclose(f);
}

static void duplicados_e_limites(void) {
    const char *arq = "build/m11_proprio.txt";
    char t79[80], a79[80];
    memset(t79, 'T', 79); t79[79] = '\0';
    memset(a79, 'R', 79); a79[79] = '\0';

    t_lse *l = lse_criar(); assert(l);
    nova(l, 5, "Primeira", "X", 10);
    nova(l, 5, "Segunda", "Y", 20);      /* mesmo id */
    nova(l, 0, t79, a79, 0);             /* id 0, duracao 0, 79 chars */
    assert(biblioteca_salvar(l, arq));
    lse_destruir(l, musica_destruir);

    l = biblioteca_carregar(arq);
    assert(l && lse_tamanho(l) == 3);     /* duplicata preservada */
    int id = 5;
    t_musica *m = lse_buscar(l, &id, comparar_id);
    assert(m && strcmp(m->titulo, "Primeira") == 0); /* primeira ocorrencia */
    id = 0;
    m = lse_buscar(l, &id, comparar_id);
    assert(m && m->duracao == 0);
    assert(strcmp(m->titulo, t79) == 0 && strcmp(m->artista, a79) == 0);
    lse_destruir(l, musica_destruir);
    assert(remove(arq) == 0);
}

static void fila_com_repetidas(void) {
    t_lse *l = lse_criar(); assert(l);
    t_musica *a = nova(l, 1, "A", "X", 1);
    t_musica *b = nova(l, 2, "B", "X", 1);
    t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p, a));
    assert(player_enfileirar(p, b) && player_enfileirar(p, b) && player_enfileirar(p, b));
    for (int i = 0; i < 3; i++) {
        assert(player_proximo(p) && player_atual(p) == b);
    }
    assert(!player_proximo(p) && !player_proxima(p));
    player_destruir(p);
    lse_destruir(l, musica_destruir);
}

static void invalido_preserva_sessao(void) {
    const char *ruim = "build/m11_ruim.txt";
    t_lse *l = lse_criar(); assert(l);
    t_musica *a = nova(l, 1, "A", "X", 1);
    t_musica *b = nova(l, 2, "B", "X", 1);
    t_player *p = player_criar(); assert(p);
    assert(player_reproduzir(p, a) && player_enfileirar(p, b));

    escrever(ruim, "1;Ok;X;5\nlinha sem campos\n");
    assert(biblioteca_carregar(ruim) == NULL);
    escrever(ruim, "1;Ok;X;abc\n");
    assert(biblioteca_carregar(ruim) == NULL);
    assert(biblioteca_carregar("build/nao_existe_m11.txt") == NULL);
    assert(remove(ruim) == 0);

    /* a sessao antiga nao foi tocada */
    assert(lse_tamanho(l) == 2 && player_atual(p) == a && player_proxima(p) == b);
    assert(player_proximo(p) && player_atual(p) == b);
    player_destruir(p);
    lse_destruir(l, musica_destruir);
}

static void salvar_impossivel(void) {
    t_lse *l = lse_criar(); assert(l);
    nova(l, 1, "A", "X", 1);
    assert(!biblioteca_salvar(l, "build/pasta_que_nao_existe/x.txt"));
    assert(lse_tamanho(l) == 1);
    lse_destruir(l, musica_destruir);
}

static void troca_segura(void) {
    const char *arq = "build/m11_troca.txt";
    t_lse *velha = lse_criar(); assert(velha);
    t_musica *v = nova(velha, 1, "Velha", "X", 1);
    assert(biblioteca_salvar(velha, arq));
    t_player *pv = player_criar(); assert(pv);
    assert(player_reproduzir(pv, v));

    t_lse *nv = biblioteca_carregar(arq); assert(nv);   /* 1. prepara tudo */
    t_player *pn = player_criar(); assert(pn);
    player_destruir(pv);                                /* 2. player antigo */
    lse_destruir(velha, musica_destruir);               /* 3. biblioteca antiga */
    assert(!player_atual(pn) && lse_tamanho(nv) == 1);
    player_destruir(pn);
    lse_destruir(nv, musica_destruir);
    assert(remove(arq) == 0);
}

int main(void) {
    duplicados_e_limites();
    fila_com_repetidas();
    invalido_preserva_sessao();
    salvar_impossivel();
    troca_segura();
    puts("M11: teste proprio aprovado");
    return 0;
}
