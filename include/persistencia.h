/**
 * @file   persistencia.h
 * @brief  Módulo de Persistência — leitura do CSV e exportação de relatórios.
 *
 * Encapsula todas as operações de I/O em ficheiro, isolando o resto
 * da aplicação dos detalhes do formato de armazenamento.
 *
 * Formato do CSV (AirQualityUCI):
 *   - Separador de campos: ';'
 *   - Separador decimal:   ',' (europeu)
 *   - Primeira linha:      cabeçalho (ignorado)
 *   - Valor em falta:      -200
 *   - Duas colunas vazias no final de cada linha
 */

#ifndef PERSISTENCIA_H
#define PERSISTENCIA_H

#include "dominio.h"
#include "estatistica.h"

/* =========================================================================
 * Protótipos de funções
 * ========================================================================= */

/**
 * @brief  Carrega leituras a partir do ficheiro CSV para a colecção.
 *
 * A colecção deve já estar inicializada antes desta chamada.
 * Os registos são adicionados um a um com colecao_adicionar().
 * Linhas malformadas (menos de 15 campos) são silenciosamente ignoradas.
 *
 * @param  caminho  Caminho para o ficheiro CSV.
 * @param  col      Colecção de destino (já inicializada).
 * @return Número de registos carregados com sucesso, ou -1 em erro de abertura.
 */
int carregar_csv(const char *caminho, ColecaoLeituras *col);

/**
 * @brief  Exporta um relatório de texto com estatísticas e anomalias.
 *
 * O ficheiro inclui:
 *   - Data/hora da geração do relatório
 *   - Total de registos analisados e número de válidos
 *   - Tabela de estatísticas (média, mediana, moda, desvio padrão, min, max)
 *   - Lista de anomalias (data, hora, valor de CO)
 *
 * @param  caminho  Caminho do ficheiro de saída.
 * @param  col      Colecção de leituras.
 * @param  stats    Estatísticas já calculadas.
 * @return 0 em caso de sucesso, -1 em erro de escrita.
 */
int exportar_relatorio(const char *caminho,
                       const ColecaoLeituras *col,
                       const EstatisticasCO  *stats);

#endif /* PERSISTENCIA_H */
