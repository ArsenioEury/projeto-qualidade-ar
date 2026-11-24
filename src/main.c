/**
 * @file   main.c
 * @brief  Ponto de entrada do Sistema de Análise de Qualidade do Ar.
 *
 * Responsabilidades do main:
 *   1. Inicializar a colecção dinâmica de leituras.
 *   2. Lançar o loop de menu (executar_menu).
 *   3. Garantir a libertação de toda a memória ao sair (colecao_destruir).
 *
 * Toda a lógica de negócio e I/O está nos módulos:
 *   - dominio.c     → estruturas e gestão dinâmica de memória
 *   - estatistica.c → cálculos estatísticos e deteção de outliers
 *   - persistencia.c→ leitura do CSV e exportação de relatórios
 *   - interface.c   → menus e interação com o utilizador
 */

#include "dominio.h"
#include "interface.h"

#include <stdio.h>
#include <stdlib.h>

/* =========================================================================
 * Função principal
 * ========================================================================= */
int main(void) {

    /* ---- Inicializar a colecção dinâmica de leituras ---- */
    ColecaoLeituras col;
    if (colecao_inicializar(&col) != 0) {
        fprintf(stderr, "[ERRO FATAL] Nao foi possivel inicializar a coleccao.\n");
        return EXIT_FAILURE;
    }

    /* ---- Lançar o menu principal ---- */
    executar_menu(&col);

    /* ---- Libertar toda a memória dinâmica antes de sair ---- */
    colecao_destruir(&col);

    return EXIT_SUCCESS;
}
