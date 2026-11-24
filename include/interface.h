/**
 * @file   interface.h
 * @brief  Módulo de Interface — interação com o utilizador via terminal.
 *
 * Responsável por:
 *   - Apresentar o menu principal e sub-menus
 *   - Ler e validar entradas do utilizador
 *   - Formatar e mostrar resultados no ecrã
 *   - Invocar as operações dos outros módulos em resposta às escolhas
 */

#ifndef INTERFACE_H
#define INTERFACE_H

#include "dominio.h"
#include "estatistica.h"

/* =========================================================================
 * Protótipos de funções
 * ========================================================================= */

/**
 * @brief  Limpa o ecrã (compatível com Windows e Unix).
 */
void limpar_ecra(void);

/**
 * @brief  Pausa a execução e aguarda que o utilizador prima Enter.
 */
void pausar(void);

/**
 * @brief  Apresenta o cabeçalho decorativo do programa.
 */
void mostrar_cabecalho(void);

/**
 * @brief  Apresenta o menu principal e devolve a opção escolhida.
 * @return Inteiro correspondente à opção (0–5).
 */
int mostrar_menu_principal(void);

/**
 * @brief  Opção 1 — carrega (ou recarrega) o dataset do ficheiro CSV.
 * @param  col  Colecção a preencher.
 */
void menu_carregar_dataset(ColecaoLeituras *col);

/**
 * @brief  Opção 2 — calcula e apresenta as estatísticas gerais de CO.
 * @param  col    Colecção de leituras.
 * @param  stats  Estrutura de estatísticas (actualizada pela função).
 */
void menu_mostrar_estatisticas(const ColecaoLeituras *col,
                               EstatisticasCO        *stats);

/**
 * @brief  Opção 3 — detecta e lista as anomalias de CO.
 * @param  col    Colecção de leituras.
 * @param  stats  Estatísticas calculadas (usadas como referência).
 */
void menu_listar_anomalias(const ColecaoLeituras *col,
                           const EstatisticasCO  *stats);

/**
 * @brief  Opção 4 — exporta o relatório de anomalias para ficheiro.
 * @param  col    Colecção de leituras.
 * @param  stats  Estatísticas calculadas.
 */
void menu_exportar_relatorio(const ColecaoLeituras *col,
                             const EstatisticasCO  *stats);

/**
 * @brief  Opção 5 — adiciona manualmente uma nova leitura à colecção.
 * @param  col  Colecção a expandir.
 */
void menu_adicionar_leitura(ColecaoLeituras *col);

/**
 * @brief  Loop principal do programa: repete o menu até o utilizador sair.
 * @param  col  Colecção de leituras (gerida externamente pelo main).
 */
void executar_menu(ColecaoLeituras *col);

#endif /* INTERFACE_H */
