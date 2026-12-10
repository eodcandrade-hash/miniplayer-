/* MiniPlayer (M11): menu de texto. Nao cria TAD novo: so usa a lista (lse),
 * a musica, o player e a persistencia. A reproducao e simulada (so imprime).
 *
 * Quem e dono de quem:
 *   - a BIBLIOTECA e dona das musicas;
 *   - o PLAYER so guarda referencias para musicas da biblioteca.
 * Por isso o player e sempre destruido ANTES da biblioteca. */
#include "lse.h"
#include "miniplayer.h"
#include "musica.h"
#include "persistencia.h"
#include "player.h"
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PADRAO "data/biblioteca.txt"
#define TAM 128

static t_lse *biblioteca; /* todas as musicas */
static t_player *player;  /* o que esta tocando, historico e fila */

/* ---------- ler do teclado ---------- */

/* Mostra a pergunta e le uma linha (sem o '\n'). Retorna 0 se a entrada acabou. */
static int ler(const char *pergunta, char *buf) {
    printf("%s", pergunta);
    if (fgets(buf, TAM, stdin) == NULL) {
        return 0;
    }
    if (strchr(buf, '\n') == NULL) { /* linha maior que o buffer: joga fora o resto */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

/* Le um numero inteiro. Se for invalido, mostra "erro" e retorna 0. */
static int ler_numero(const char *pergunta, int *n, const char *erro) {
    char linha[TAM];
    char *fim;
    if (!ler(pergunta, linha)) {
        return 0;
    }
    errno = 0;
    long v = strtol(linha, &fim, 10);
    if (linha[0] == '\0' || *fim != '\0' || errno != 0 || v < INT_MIN || v > INT_MAX) {
        puts(erro);
        return 0;
    }
    *n = (int)v;
    return 1;
}

/* Le um texto de 1 a 79 caracteres, sem ';' (o ';' separa os campos no arquivo). */
static int ler_texto(const char *pergunta, char *buf, const char *erro) {
    if (!ler(pergunta, buf)) {
        return 0;
    }
    if (buf[0] == '\0' || strlen(buf) > 79 || strchr(buf, ';') != NULL) {
        puts(erro);
        return 0;
    }
    return 1;
}

/* ---------- musicas ---------- */

/* Para lse_buscar: retorna 0 quando o id da musica e o procurado. */
static int mesmo_id(const void *carga, const void *chave) {
    const t_musica *m = carga;
    return m->id != *(const int *)chave;
}

/* Pergunta um ID e devolve a musica (a primeira, se houver ids repetidos).
 * NULL se o ID for invalido ou nao existir. */
static t_musica *pedir_musica(void) {
    int id;
    if (!ler_numero("ID da musica: ", &id, "ID invalido.")) {
        return NULL;
    }
    t_musica *m = lse_buscar(biblioteca, &id, mesmo_id);
    if (m == NULL) {
        puts("Musica nao encontrada.");
    }
    return m;
}

static void mostrar(const char *rotulo, const t_musica *m) {
    if (m == NULL) {
        printf("%s: (nenhuma)\n", rotulo);
    } else {
        printf("%s: %s - %s (id %d)\n", rotulo, m->titulo, m->artista, m->id);
    }
}

static int posicao; /* contador para a listagem */

static void mostrar_linha(void *carga) {
    const t_musica *m = carga;
    printf("  [%d] id=%d | %s | %s | %d s\n", ++posicao, m->id, m->titulo, m->artista,
           m->duracao);
}

static void cadastrar(void) {
    int id, duracao;
    char titulo[TAM], artista[TAM];
    if (!ler_numero("ID (inteiro): ", &id, "ID invalido.")) {
        return;
    }
    if (lse_buscar(biblioteca, &id, mesmo_id) != NULL) {
        puts("Ja existe musica com esse ID; use outro.");
        return;
    }
    if (!ler_texto("Titulo: ", titulo, "Titulo invalido (1 a 79 caracteres, sem ';').") ||
        !ler_texto("Artista: ", artista, "Artista invalido (1 a 79 caracteres, sem ';').") ||
        !ler_numero("Duracao em segundos (>= 0): ", &duracao, "Duracao invalida.")) {
        return;
    }
    if (duracao < 0) {
        puts("Duracao invalida.");
        return;
    }
    t_musica *m = musica_criar(id, titulo, artista, duracao);
    if (m == NULL || !lse_inserir_fim(biblioteca, m)) {
        musica_destruir(m); /* se nao entrou na lista, ainda e nossa (aceita NULL) */
        puts("Falha ao cadastrar.");
        return;
    }
    puts("Musica cadastrada.");
}

/* ---------- salvar e carregar ---------- */

/* Pergunta o nome do arquivo (Enter = arquivo padrao). */
static int pedir_arquivo(char *arquivo) {
    if (!ler("Arquivo (Enter = " PADRAO "): ", arquivo)) {
        return 0;
    }
    if (arquivo[0] == '\0') {
        strcpy(arquivo, PADRAO);
    }
    return 1;
}

static void salvar(void) {
    char arquivo[TAM];
    if (!pedir_arquivo(arquivo)) {
        return;
    }
    if (biblioteca_salvar(biblioteca, arquivo)) {
        printf("Biblioteca salva em %s.\n", arquivo);
    } else {
        printf("Erro ao salvar em %s.\n", arquivo);
    }
}

/* Carregar = trocar a biblioteca E o player.
 * Primeiro prepara os NOVOS; se algum falhar, os antigos continuam como estavam.
 * So depois apaga os antigos: player primeiro, biblioteca depois. */
static void carregar(void) {
    char arquivo[TAM];
    if (!pedir_arquivo(arquivo)) {
        return;
    }
    t_lse *nova = biblioteca_carregar(arquivo);
    if (nova == NULL) {
        printf("Erro ao carregar %s. Sessao mantida.\n", arquivo);
        return;
    }
    t_player *novo = player_criar();
    if (novo == NULL) {
        lse_destruir(nova, musica_destruir);
        puts("Falta de memoria. Sessao mantida.");
        return;
    }
    player_destruir(player);
    lse_destruir(biblioteca, musica_destruir);
    biblioteca = nova;
    player = novo;
    printf("Biblioteca carregada de %s (%d musicas). Player reiniciado.\n", arquivo,
           lse_tamanho(biblioteca));
}

/* ---------- menu ---------- */

static void menu(void) {
    puts("\n=== MiniPlayer ===");
    puts(" 1 Cadastrar musica      2 Listar biblioteca   3 Localizar por ID");
    puts(" 4 Tocar musica (ID)     5 Enfileirar (ID)     6 Musica atual");
    puts(" 7 Ver proxima da fila   8 Proximo (consome)   9 Anterior");
    puts("10 Avancar              11 Salvar             12 Carregar");
    puts(" 0 Sair");
}

/* Depois de uma acao do player: mostra o que esta tocando, ou a mensagem de erro. */
static void mostrar_resultado(int deu_certo, const char *erro) {
    if (deu_certo) {
        mostrar("Tocando", player_atual(player));
    } else {
        puts(erro);
    }
}

/* Executa uma opcao do menu. */
static void executar(int op) {
    t_musica *m;
    switch (op) {
    case 1:
        cadastrar();
        break;
    case 2:
        printf("Biblioteca (%d musicas):\n", lse_tamanho(biblioteca));
        posicao = 0;
        lse_percorrer(biblioteca, mostrar_linha);
        break;
    case 3:
        if ((m = pedir_musica()) != NULL) {
            mostrar("Encontrada", m);
        }
        break;
    case 4:
        if ((m = pedir_musica()) != NULL) {
            mostrar_resultado(player_reproduzir(player, m), "Nao foi possivel tocar.");
        }
        break;
    case 5:
        if ((m = pedir_musica()) != NULL && player_enfileirar(player, m)) {
            mostrar("Enfileirada", m);
        }
        break;
    case 6:
        mostrar("Atual", player_atual(player));
        break;
    case 7:
        if ((m = player_proxima(player)) != NULL) {
            mostrar("Proxima da fila", m);
        } else {
            puts("Fila vazia.");
        }
        break;
    case 8:
        mostrar_resultado(player_proximo(player), "Nao ha proxima musica na fila.");
        break;
    case 9:
        mostrar_resultado(player_anterior(player), "Nao ha musica anterior.");
        break;
    case 10:
        mostrar_resultado(player_avancar(player), "Nao ha para onde avancar.");
        break;
    case 11:
        salvar();
        break;
    case 12:
        carregar();
        break;
    default:
        puts("Opcao invalida.");
    }
}

int main(void) {
    biblioteca = lse_criar();
    player = player_criar();
    if (biblioteca == NULL || player == NULL) {
        fputs("Falta de memoria.\n", stderr);
        player_destruir(player);
        lse_destruir(biblioteca, musica_destruir);
        return 1;
    }
    miniplayer_exibir_apresentacao();

    int op = -1;
    while (op != 0) {
        menu();
        if (!ler_numero("Opcao: ", &op, "Opcao invalida.")) {
            if (feof(stdin)) {
                break; /* acabou a entrada */
            }
            op = -1; /* nao saia: so volte ao menu */
        } else {
            executar(op);
        }
    }
    puts("Encerrando.");
    player_destruir(player);                   /* primeiro o player... */
    lse_destruir(biblioteca, musica_destruir); /* ...depois a biblioteca */
    return 0;
}
