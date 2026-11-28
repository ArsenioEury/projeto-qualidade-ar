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
 * @brief  Apresenta o menu principal (com registos/capacidade actuais)
 *         e devolve a opção escolhida.
 * @param  colecao  Colecção de registos para exibir o estado no cabeçalho.
 * @return Inteiro correspondente à opção (0–5).
 */
int mostrar_menu_principal(const ColecaoRegistos *colecao);

/**
 * @brief  Opção 1 — carrega (ou recarrega) o dataset de um ficheiro CSV.
 * @param  colecao  Colecção a preencher.
 */
void menu_carregar_dataset(ColecaoRegistos *colecao);

/**
 * @brief  Opção 2 — escolhe o sensor, calcula e apresenta as estatísticas.
 * @param  colecao  Colecção de registos.
 * @param  stats    Estrutura de estatísticas (actualizada pela função).
 */
void menu_mostrar_estatisticas(const ColecaoRegistos *colecao,
                               EstatisticasSensor    *stats);

/**
 * @brief  Opção 3 — escolhe o sensor, detecta e lista as anomalias.
 * @param  colecao  Colecção de registos.
 * @param  stats    Estrutura de estatísticas (actualizada para o sensor).
 */
void menu_listar_anomalias(const ColecaoRegistos *colecao,
                           EstatisticasSensor    *stats);

/**
 * @brief  Opção 4 — escolhe o sensor e exporta o relatório para ficheiro.
 * @param  colecao  Colecção de registos.
 * @param  stats    Estrutura de estatísticas (actualizada para o sensor).
 */
void menu_exportar_relatorio(const ColecaoRegistos *colecao,
                             EstatisticasSensor    *stats);

/**
 * @brief  Opção 5 — adiciona manualmente um novo registo à colecção.
 * @param  colecao  Colecção a expandir.
 */
void menu_adicionar_leitura(ColecaoRegistos *colecao);

/**
 * @brief  Loop principal do programa: repete o menu até o utilizador sair.
 * @param  colecao  Colecção de registos (gerida externamente pelo main).
 */
void executar_menu(ColecaoRegistos *colecao);

#endif /* INTERFACE_H */
