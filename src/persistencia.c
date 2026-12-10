#include "persistencia.h"
#include "musica.h"
#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TEXTO_MAX 79 /* titulo e artista: no maximo 79 caracteres */
#define LINHA_MAX 255 /* uma linha do arquivo: no maximo 255 caracteres */

/* Titulo/artista valido: de 1 a 79 caracteres e sem ';', CR ou LF. */
static int texto_valido(const char *s) {
    size_t n = strlen(s);
    return n >= 1 && n <= TEXTO_MAX && strcspn(s, ";\r\n") == n;
}

/* ================= SALVAR ================= */

/* lse_percorrer so entrega a musica (nao entrega o arquivo). Por isso o
 * arquivo e o "deu erro?" ficam nesta variavel privada do arquivo. */
static struct {
    FILE *arquivo;
    int erro; /* 0 = tudo certo, 1 = deu erro */
} contexto;

/* Passo 1: confere se a musica pode ser gravada. Nao escreve nada. */
static void validar(void *carga) {
    const t_musica *m = carga;
    if (!texto_valido(m->titulo) || !texto_valido(m->artista) || m->duracao < 0) {
        contexto.erro = 1;
    }
}

/* Passo 3: escreve uma linha "id;titulo;artista;duracao". */
static void gravar(void *carga) {
    const t_musica *m = carga;
    if (fprintf(contexto.arquivo, "%d;%s;%s;%d\n", m->id, m->titulo, m->artista,
                m->duracao) < 0) {
        contexto.erro = 1;
    }
}

/* Salva a biblioteca no arquivo. Retorna 1 se deu certo e 0 se deu erro.
 * Valida ANTES de abrir com "w": fopen("w") apaga o arquivo antigo, entao uma
 * musica invalida nao pode destruir o que ja estava salvo. */
int biblioteca_salvar(const t_lse *biblioteca, const char *caminho) {
    if (biblioteca == NULL || caminho == NULL || caminho[0] == '\0') {
        return 0;
    }
    contexto.erro = 0;
    lse_percorrer(biblioteca, validar); /* 1) valida tudo */
    if (contexto.erro) {
        return 0;
    }
    contexto.arquivo = fopen(caminho, "w"); /* 2) abre */
    if (contexto.arquivo == NULL) {
        return 0;
    }
    lse_percorrer(biblioteca, gravar); /* 3) grava */
    if (ferror(contexto.arquivo)) {
        contexto.erro = 1;
    }
    if (fclose(contexto.arquivo) != 0) { /* 4) fecha e confere */
        contexto.erro = 1;
    }
    return !contexto.erro;
}

/* ================= CARREGAR ================= */

/* Le uma linha do arquivo para "buf" (sem o fim de linha).
 * Retorna 1 se leu, 0 se o arquivo acabou, -1 se a linha e invalida
 * (grande demais ou com caractere '\0'). Aceita LF, CRLF e ultima linha sem
 * quebra. Le caractere a caractere (fgetc) para poder contar e achar o '\0'. */
static int ler_linha(FILE *f, char *buf) {
    int n = 0;
    int c;
    while ((c = fgetc(f)) != EOF && c != '\n') {
        if (c == '\0' || n == LINHA_MAX) {
            return -1;
        }
        buf[n++] = (char)c;
    }
    if (c == EOF && n == 0) {
        return 0; /* acabou o arquivo */
    }
    if (c == '\n' && n > 0 && buf[n - 1] == '\r') {
        n--; /* CRLF: tira o CR */
    }
    buf[n] = '\0';
    return 1;
}

/* Converte texto em int: sinal opcional + digitos, sem espaco, texto inteiro,
 * dentro do intervalo de int. Retorna 1 se deu certo, 0 se invalido. */
static int ler_int(const char *s, int *saida) {
    const char *d = s;
    if (*d == '+' || *d == '-') {
        d++;
    }
    if (!isdigit((unsigned char)*d)) {
        return 0; /* vazio, so sinal, espaco ou letra */
    }
    char *fim;
    errno = 0;
    long v = strtol(s, &fim, 10);
    if (errno != 0 || *fim != '\0' || v < INT_MIN || v > INT_MAX) {
        return 0;
    }
    *saida = (int)v;
    return 1;
}

/* Transforma "id;titulo;artista;duracao" em uma musica nova.
 * Devolve NULL se a linha for invalida. Troca cada ';' por '\0' para separar
 * os quatro campos dentro da propria linha. */
static t_musica *linha_para_musica(char *linha) {
    char *campo[4] = {linha};
    int n = 1;
    for (char *c = linha; *c != '\0'; c++) {
        if (*c == ';') {
            if (n == 4) {
                return NULL; /* campos demais */
            }
            *c = '\0';
            campo[n++] = c + 1;
        }
    }
    int id, duracao;
    if (n != 4 || !ler_int(campo[0], &id) || !ler_int(campo[3], &duracao) ||
        duracao < 0 || !texto_valido(campo[1]) || !texto_valido(campo[2])) {
        return NULL;
    }
    return musica_criar(id, campo[1], campo[2], duracao);
}

/* Le o arquivo e devolve uma lista NOVA com as musicas, na mesma ordem.
 * Arquivo vazio = lista vazia. Retorna NULL em qualquer erro; nesse caso
 * fecha o arquivo e libera tudo o que ja tinha sido criado. */
t_lse *biblioteca_carregar(const char *caminho) {
    if (caminho == NULL || caminho[0] == '\0') {
        return NULL;
    }
    FILE *f = fopen(caminho, "r");
    if (f == NULL) {
        return NULL;
    }
    t_lse *lista = lse_criar();
    char linha[LINHA_MAX + 1];
    int erro = (lista == NULL);
    int r;
    while (!erro && (r = ler_linha(f, linha)) != 0) {
        t_musica *m = (r > 0) ? linha_para_musica(linha) : NULL;
        if (m == NULL) {
            erro = 1;
        } else if (!lse_inserir_fim(lista, m)) {
            musica_destruir(m); /* nao entrou na lista: ainda e nossa */
            erro = 1;
        }
    }
    if (ferror(f)) {
        erro = 1;
    }
    if (fclose(f) != 0) {
        erro = 1;
    }
    if (erro) {
        lse_destruir(lista, musica_destruir); /* libera o que foi carregado */
        return NULL;
    }
    return lista;
}
