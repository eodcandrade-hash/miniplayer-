/* Demonstracao da M10: salvar e carregar em EXECUCOES diferentes.
 *   ./build/demo salvar   data/biblioteca.txt   (cria 3 musicas e grava)
 *   ./build/demo carregar data/biblioteca.txt   (le o arquivo e mostra) */
#include "lse.h"
#include "musica.h"
#include "persistencia.h"
#include <stdio.h>
#include <string.h>

static void mostrar(void *carga) {
    const t_musica *m = carga;
    printf("%d;%s;%s;%d\n", m->id, m->titulo, m->artista, m->duracao);
}

int main(int argc, char **argv) {
    if (argc != 3) {
        puts("uso: demo salvar|carregar arquivo");
        return 1;
    }
    if (strcmp(argv[1], "salvar") == 0) {
        t_lse *biblioteca = lse_criar();
        lse_inserir_fim(biblioteca, musica_criar(1, "Aquarela", "Toquinho", 240));
        lse_inserir_fim(biblioteca, musica_criar(2, "Asa Branca", "Luiz Gonzaga", 180));
        lse_inserir_fim(biblioteca, musica_criar(1, "Aquarela", "Toquinho", 240));
        int ok = biblioteca_salvar(biblioteca, argv[2]);
        printf(ok ? "Salvo em %s\n" : "Erro ao salvar em %s\n", argv[2]);
        lse_destruir(biblioteca, musica_destruir);
        return !ok;
    }
    t_lse *biblioteca = biblioteca_carregar(argv[2]);
    if (biblioteca == NULL) {
        puts("Erro ao carregar");
        return 1;
    }
    printf("Carregadas %d musicas:\n", lse_tamanho(biblioteca));
    lse_percorrer(biblioteca, mostrar);
    lse_destruir(biblioteca, musica_destruir);
    return 0;
}
