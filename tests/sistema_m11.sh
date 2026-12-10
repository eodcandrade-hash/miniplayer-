#!/bin/sh
# Teste de SISTEMA da M11: usa o programa pelo menu (stdin) em execucoes
# separadas. Uso: make test_sistema   (ou)   sh tests/sistema_m11.sh [binario]
# Cada verificacao imprime OK/FALHA; o script termina com erro se algo falhar.
BIN=${1:-build/miniplayer}
ARQ=build/sistema_m11.txt
INVALIDO=build/sistema_m11_invalido.txt
FALHAS=0
rm -f "$ARQ" "$INVALIDO"

# verifica "texto esperado" na saida guardada em $SAIDA
confere() {
    if printf '%s\n' "$SAIDA" | grep -qF -- "$2"; then
        echo "OK    $1"
    else
        echo "FALHA $1 (esperado: $2)"; FALHAS=$((FALHAS+1))
    fi
}
# verifica que o texto NAO aparece
nao_confere() {
    if printf '%s\n' "$SAIDA" | grep -qF -- "$2"; then
        echo "FALHA $1 (nao deveria aparecer: $2)"; FALHAS=$((FALHAS+1))
    else
        echo "OK    $1"
    fi
}

echo "== Execucao 1: cenario obrigatorio e salvar =="
SAIDA=$(printf '%s\n' \
  1 1 A "Artista A" 10   1 2 B "Artista B" 20   1 3 C "Artista C" 30 \
  4 1   5 2   5 3 \
  8  9  7  10  9  8  10  7 \
  11 "$ARQ" 0 | "$BIN")
echo "$SAIDA" | grep -E 'Tocando|Proxima|Fila|avancar|salva' | sed 's/^Opcao: //'
confere "proximo -> B"            "Opcao: Tocando: B - Artista B (id 2)"
confere "anterior -> A"           "Opcao: Tocando: A - Artista A (id 1)"
confere "proxima continua C"      "Proxima da fila: C - Artista C (id 3)"
confere "proximo final -> C"      "Opcao: Tocando: C - Artista C (id 3)"
confere "avancar falha"           "Nao ha para onde avancar."
confere "fila vazia no fim"       "Fila vazia."
confere "biblioteca salva"        "Biblioteca salva em $ARQ."

echo "== Execucao 2: recuperar em OUTRO processo =="
SAIDA=$(printf '%s\n' 12 "$ARQ" 2 6 7 8 9 10 0 | "$BIN")
echo "$SAIDA" | grep -E 'carregada|\[[0-9]\]|Atual|Fila|Nao ha' | sed 's/^Opcao: //'
confere "3 musicas carregadas"    "Biblioteca carregada de $ARQ (3 musicas). Player reiniciado."
confere "campos e ordem (1o)"     "[1] id=1 | A | Artista A | 10 s"
confere "campos e ordem (2o)"     "[2] id=2 | B | Artista B | 20 s"
confere "campos e ordem (3o)"     "[3] id=3 | C | Artista C | 30 s"
confere "player vazio: atual"     "Atual: (nenhuma)"
confere "player vazio: fila"      "Fila vazia."
confere "player vazio: proximo"   "Nao ha proxima musica na fila."
confere "player vazio: anterior"  "Nao ha musica anterior."
confere "player vazio: avancar"   "Nao ha para onde avancar."

echo "== Execucao 3: arquivos invalidos preservam a sessao =="
printf '1;Ok;Artista;10\nlinha sem campos\n' > "$INVALIDO"
SAIDA=$(printf '%s\n' \
  1 -7 Local "Artista L" 5  4 -7 \
  12 "$INVALIDO"  12 build/nao_existe.txt  2  6  0 | "$BIN")
echo "$SAIDA" | grep -E 'Erro|Atual|\[[0-9]\]|Biblioteca \(' | sed 's/^Opcao: //'
confere "invalido recusado"       "Erro ao carregar $INVALIDO. Sessao mantida."
confere "inexistente recusado"    "Erro ao carregar build/nao_existe.txt. Sessao mantida."
confere "biblioteca intacta"      "Biblioteca (1 musicas):"
confere "musica local ainda la"   "[1] id=-7 | Local | Artista L | 5 s"
confere "player intacto"          "Atual: Local - Artista L (id -7)"
nao_confere "nada do invalido"    "linha sem campos"

echo "== Execucao 4: entradas invalidas e vazias =="
SAIDA=$(printf '%s\n' abc 99 -3 "" 8 9 10 7 6 \
  1 abc \
  1 5 "" \
  1 5 "x;y" \
  1 5 Titulo Art -9 \
  3 abc  3 404  4 404  5 404  2  0 | "$BIN")
confere "opcao nao numerica"      "Opcao invalida."
confere "ID nao numerico"          "ID invalido."
confere "titulo vazio"            "Titulo invalido"
confere "titulo com ;"            "Titulo invalido"
confere "duracao negativa"        "Duracao invalida."
confere "ID inexistente"          "Musica nao encontrada."
confere "biblioteca continua vazia" "Biblioteca (0 musicas):"
confere "encerra normalmente"     "Encerrando."

echo "== Execucao 5: fim de entrada (EOF) sem encerrar abruptamente =="
SAIDA=$(printf '1\n7\nTit' | "$BIN"); STATUS=$?
confere "EOF encerra com limpeza" "Encerrando."
[ "$STATUS" -eq 0 ] && echo "OK    codigo de saida 0" || { echo "FALHA codigo de saida $STATUS"; FALHAS=$((FALHAS+1)); }

rm -f "$ARQ" "$INVALIDO"
if [ "$FALHAS" -eq 0 ]; then echo "SISTEMA M11: aprovado"; else echo "SISTEMA M11: $FALHAS falha(s)"; exit 1; fi
