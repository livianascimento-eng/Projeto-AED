CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic -g -Iinclude
BUILD = build
APP = $(BUILD)/miniplayer
.PHONY: all test test_futuras test_m01 clean
all: $(APP)
$(BUILD):
	mkdir -p $(BUILD)
$(APP): src/main.c src/miniplayer.c src/player.c src/pilha.c src/lse.c include/miniplayer.h include/player.h include/pilha.h include/lse.h include/musica.h | $(BUILD)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@
$(BUILD)/test_musica: tests/test_musica.c src/musica.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_lse: tests/test_lse.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_pilha: tests/test_pilha.c src/pilha.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
$(BUILD)/test_fila: tests/test_fila.c src/fila.c src/lse.c | $(BUILD)
	$(CC) $(CFLAGS) $^ -o $@
test_futuras: $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila
	@set -e; for t in $(BUILD)/test_musica $(BUILD)/test_lse $(BUILD)/test_pilha $(BUILD)/test_fila; do echo "== $$t =="; ./$$t; done
clean:
	rm -rf $(BUILD)

# Testes das etapas implementadas; os testes futuros continuam disponiveis.
ARQUIVOS_MISSOES := $(wildcard missoes/M*/Makefile.incremental)
TESTES_MISSOES := $(patsubst missoes/M%/Makefile.incremental,test_m%,$(ARQUIVOS_MISSOES))
-include $(ARQUIVOS_MISSOES)
.PHONY: test_missoes
test_m01: $(BUILD)/test_musica
	./$(BUILD)/test_musica
test_missoes: test_m01 $(TESTES_MISSOES)
test: test_missoes $(BUILD)/test_lse
	./$(BUILD)/test_lse

.PHONY: test_proprios
build/test_proprios: tests/test_m05_m08_proprios.c src/player.c src/pilha.c src/fila.c src/lse.c $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) $(filter %.c,$^) -o $@
test_proprios: build/test_proprios
	./build/test_proprios
test: test_proprios test_futuras

# Teste extra: requer GNU ld (usado no Linux).
.PHONY: test_falhas
build/test_falhas: tests/test_falhas.c src/player.c src/pilha.c src/fila.c src/lse.c $(wildcard include/*.h) | $(BUILD)
	$(CC) $(CFLAGS) $(filter %.c,$^) -Wl,--wrap=malloc -Wl,--wrap=free -o $@
test_falhas: build/test_falhas
	./build/test_falhas
