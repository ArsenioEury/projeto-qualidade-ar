# =============================================================================
# Makefile — Gestor de Qualidade do Ar
# =============================================================================

CC      = gcc
CFLAGS  = -std=c17 -Wall -Wextra -Wpedantic -Iinclude
LDFLAGS = -lm

# Deteção do sistema operativo
ifeq ($(OS),Windows_NT)
    TARGET = gestor_ar.exe
else
    TARGET = gestor_ar
endif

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
ifeq ($(OS),Windows_NT)
	del /Q /F $(subst /,\,$(OBJS)) $(TARGET)
else
	rm -f $(OBJS) $(TARGET)
endif

# Declara alvos que não são ficheiros
.PHONY: all clean
