CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
BUILD = build
APP = $(BUILD)/miniplayer
.PHONY: all test clean
all: $(APP)
$(BUILD):
	mkdir -p $(BUILD)
APP_SRC = src/main.c src/miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c
$(APP): $(APP_SRC) $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) $(APP_SRC) -o $@
$(BUILD)/test_musica: tests/test_musica.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_lse: tests/test_lse.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_pilha: tests/test_pilha.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_fila: tests/test_fila.c src/fila.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
test: $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila
	@set -e; for t in $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila; do echo "== $$t =="; ./$$t; done
# Demonstracao: ./build/demo salvar data/biblioteca.txt  e depois  ./build/demo carregar data/biblioteca.txt
.PHONY: demo
demo: $(BUILD)/demo
$(BUILD)/demo: src/demo.c src/persistencia.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
clean:
	rm -rf $(BUILD)

# -----------------------------------------------------------
# MiniPlayer: testes incrementais das missoes
# -----------------------------------------------------------

# Descobre automaticamente as missoes instaladas.
ARQUIVOS_MISSOES := $(wildcard missoes/M*/Makefile.incremental)

# Define os nomes dos testes, inclusive o da M02.
TESTES_MISSOES := $(patsubst missoes/M%/Makefile.incremental,test_m%,$(ARQUIVOS_MISSOES))

# Incorpora as regras de cada missao, sem alterar seus arquivos.
-include $(ARQUIVOS_MISSOES)

.PHONY: test_missoes

# Executa todos os testes das missoes instaladas.
test_missoes: $(TESTES_MISSOES)

# -----------------------------------------------------------
# M11: teste de sistema (menu em varias execucoes) e memoria
# -----------------------------------------------------------
.PHONY: test_sistema test_sistema_san
test_sistema: $(APP)
	@sh tests/sistema_m11.sh $(APP)

# Mesma verificacao com a aplicacao compilada com AddressSanitizer + UBSan.
$(BUILD)/miniplayer_san: $(APP_SRC) $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer $(APP_SRC) -o $@
test_sistema_san: $(BUILD)/miniplayer_san
	@ASAN_OPTIONS=detect_leaks=1 sh tests/sistema_m11.sh $(BUILD)/miniplayer_san

# Teste proprio da M11 (casos limite) e versao com sanitizadores.
M11P_SRC = tests/test_m11_proprio.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c
.PHONY: test_m11_proprio test_m11_proprio_san
$(BUILD)/test_m11_proprio: $(M11P_SRC) | $(BUILD)
	$(CC) $(CFLAGS) $(M11P_SRC) -o $@
test_m11_proprio: $(BUILD)/test_m11_proprio
	./$(BUILD)/test_m11_proprio
test_m11_proprio_san: | $(BUILD)
	$(CC) $(CFLAGS) -fsanitize=address,undefined -fno-omit-frame-pointer $(M11P_SRC) -o $(BUILD)/test_m11_proprio_san
	ASAN_OPTIONS=detect_leaks=1 ./$(BUILD)/test_m11_proprio_san
