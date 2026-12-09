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
$(BUILD)/test_player: tests/test_player.c src/player.c src/musica.c src/pilha.c src/fila.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_lse_fim: tests/test_lse_fim.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_app: tests/test_app.c src/miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) tests/test_app.c src/miniplayer.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c -o $@
TESTES_UNIT = $(BUILD)/test_app $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_lse_fim $(BUILD)/test_pilha $(BUILD)/test_fila $(BUILD)/test_player
test: $(TESTES_UNIT)
	@set -e; for t in $(TESTES_UNIT); do echo "== $$t =="; ./$$t; done
clean:
	rm -rf $(BUILD)

# Descobre automaticamente as missões instaladas.
ARQUIVOS_MISSOES := $(wildcard missoes/M*/Makefile.incremental)

# Define os nomes dos testes, inclusive o da M02.
TESTES_MISSOES := $(patsubst missoes/M%/Makefile.incremental,test_m%,$(ARQUIVOS_MISSOES))

# Incorpora as regras de cada missão, sem alterar seus arquivos.
-include $(ARQUIVOS_MISSOES)

.PHONY: test_missoes

# Executa todos os testes das missões instaladas.
test_missoes: $(TESTES_MISSOES)

# M09/M10: programa de demonstracao (player + fila + persistencia).
$(BUILD)/demo: demo/demo.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c include/player.h include/persistencia.h | $(BUILD)
	$(CC) $(CFLAGS) demo/demo.c src/player.c src/pilha.c src/fila.c src/lse.c src/musica.c src/persistencia.c -o $@
.PHONY: demo
demo: $(BUILD)/demo
