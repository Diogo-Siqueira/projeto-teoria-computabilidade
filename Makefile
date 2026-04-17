# ============================================================================
# Makefile — Trabalho de Teoria da Computação (Função Fatorial em C)
# ----------------------------------------------------------------------------
# Alvos:
#   make all      — compila tudo em bin/fatorial
#   make run      — compila e executa com n = 5 (padrão)
#   make run N=7  — compila e executa com n = 7
#   make exemplos — gera arquivos de execução em exemplos/
#   make clean    — remove binários e arquivos intermediários
#   make help     — lista os alvos
# ============================================================================

CC       := gcc
CFLAGS   := -std=c11 -Wall -Wextra -Wpedantic -O2
SRCDIR   := src
BINDIR   := bin
OBJDIR   := $(BINDIR)/obj

SRCS     := $(SRCDIR)/maquina_tracos.c \
            $(SRCDIR)/monolitico.c \
            $(SRCDIR)/iterativo.c \
            $(SRCDIR)/recursivo.c \
            $(SRCDIR)/iterativo_modificado.c \
            $(SRCDIR)/main.c
OBJS     := $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS))
TARGET   := $(BINDIR)/fatorial

N ?= 5

.PHONY: all run exemplos clean help

all: $(TARGET)

$(TARGET): $(OBJS) | $(BINDIR)
	$(CC) $(CFLAGS) -o $@ $(OBJS)
	@echo "[OK] Binário gerado: $@"

$(OBJDIR)/%.o: $(SRCDIR)/%.c $(SRCDIR)/maquina_tracos.h $(SRCDIR)/programas.h | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BINDIR):
	@mkdir -p $(BINDIR)

$(OBJDIR):
	@mkdir -p $(OBJDIR)

run: all
	@./$(TARGET) $(N)

exemplos: all
	@mkdir -p exemplos
	@./$(TARGET) 0 > exemplos/execucao_n0.txt
	@./$(TARGET) 3 > exemplos/execucao_n3.txt
	@./$(TARGET) 4 > exemplos/execucao_n4.txt
	@./$(TARGET) 5 > exemplos/execucao_n5.txt
	@echo "[OK] Exemplos gerados em exemplos/"

clean:
	@rm -rf $(BINDIR)
	@echo "[OK] Limpeza concluída."

help:
	@echo "Alvos disponíveis:"
	@echo "  make all       — compila o projeto"
	@echo "  make run       — executa com n = 5 (padrão)"
	@echo "  make run N=X   — executa com n = X"
	@echo "  make exemplos  — gera exemplos de saída em exemplos/"
	@echo "  make clean     — remove artefatos de build"
