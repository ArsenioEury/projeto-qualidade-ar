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

/* Suporte a UTF-8 no terminal Windows.
 * SetConsoleOutputCP(CP_UTF8) configura a página de código da saída para
 * UTF-8 (65001), eliminando caracteres corrompidos como 'ÃÇô'.
 * SetConsoleCP(CP_UTF8) faz o mesmo para a entrada (scanf/fgets). */
#ifdef _WIN32
#  include <windows.h>
#endif

/* =========================================================================
 * Função principal
 * ========================================================================= */
int main(void) {

#ifdef _WIN32
    /* Activar UTF-8 na consola Windows antes de qualquer output */
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    /* ---- Inicializar a colecção dinâmica de registos ---- */
    ColecaoRegistos colecao;
    if (colecao_inicializar(&colecao) != 0) {
        fprintf(stderr, "[ERRO FATAL] Nao foi possivel inicializar a coleccao.\n");
        return EXIT_FAILURE;
    }

    /* ---- Lançar o menu principal ---- */
    executar_menu(&colecao);

    /* ---- Libertar toda a memória dinâmica antes de sair ---- */
    colecao_destruir(&colecao);

    return EXIT_SUCCESS;
}
