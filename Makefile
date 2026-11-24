# =============================================================================
# Makefile — Gestor de Qualidade do Ar
# =============================================================================

CC      = gcc
CFLAGS  = -std=c17 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS = -lm
TARGET  = gestor_ar

# Recolhe automaticamente todos os .c dentro de src/
SRCS    = $(wildcard src/*.c)
OBJS    = $(SRCS:.c=.o)

# Regra principal
all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

# Compilação genérica de cada ficheiro .c → .o
%.o: %.c
	$(CC) $(CFLAGS) -c -o $@ $<

# Limpeza dos artefactos de compilação
clean:
	rm -f $(OBJS) $(TARGET)

# Declara alvos que não são ficheiros
.PHONY: all clean
