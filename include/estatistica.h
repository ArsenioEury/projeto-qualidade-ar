/**
 * @file   estatistica.h
 * @brief  Módulo de Estatística — cálculos e análises sobre os dados de CO.
 *
 * Todas as funções operam sobre arrays de double extraídos das leituras
 * válidas (CO != VALOR_INVALIDO).  Nenhuma função modifica os dados originais.
 *
 * Funções disponíveis:
 *   - Média aritmética
 *   - Mediana (ordena cópia interna — não altera o array original)
 *   - Moda   (arredondada a 1 casa decimal)
 *   - Desvio padrão amostral
 *   - Valor mínimo e máximo
 *   - Deteção de outliers (regra dos 2 desvios padrão)
 */

#ifndef ESTATISTICA_H
#define ESTATISTICA_H

#include "dominio.h"
#include <stddef.h>   /* size_t */

/* =========================================================================
 * Estrutura: EstatisticasCO
 * Agrega todos os resultados estatísticos num único tipo.
 * ========================================================================= */
typedef struct {
    double media;
    double mediana;
    double moda;
    double desvio_padrao;
    double minimo;
    double maximo;
    size_t n_validos;    /**< Número de amostras válidas usadas no cálculo */
} EstatisticasCO;


/* =========================================================================
 * Protótipos de funções individuais
 * ========================================================================= */

/**
 * @brief  Calcula a média aritmética de um array de doubles.
 * @param  valores  Array de valores.
 * @param  n        Número de elementos.
 * @return Média, ou 0.0 se n == 0.
 */
double calcular_media(const double *valores, size_t n);

/**
 * @brief  Calcula a mediana de um array de doubles.
 *         Cria uma cópia interna para ordenar — o array original
 *         não é modificado.
 * @param  valores  Array de valores.
 * @param  n        Número de elementos.
 * @return Mediana, ou 0.0 se n == 0.
 */
double calcular_mediana(const double *valores, size_t n);

/**
 * @brief  Calcula a moda (valor mais frequente) de um array de doubles.
 *         Os valores são arredondados a 1 casa decimal antes da contagem.
 * @param  valores  Array de valores.
 * @param  n        Número de elementos.
 * @return Moda arredondada, ou 0.0 se n == 0.
 */
double calcular_moda(const double *valores, size_t n);

/**
 * @brief  Calcula o desvio padrão amostral (divisão por n-1).
 * @param  valores  Array de valores.
 * @param  n        Número de elementos (mínimo 2 para ser significativo).
 * @return Desvio padrão, ou 0.0 se n < 2.
 */
double calcular_desvio_padrao(const double *valores, size_t n);

/**
 * @brief  Devolve o valor mínimo de um array de doubles.
 * @param  valores  Array de valores.
 * @param  n        Número de elementos.
 * @return Mínimo, ou 0.0 se n == 0.
 */
double calcular_minimo(const double *valores, size_t n);

/**
 * @brief  Devolve o valor máximo de um array de doubles.
 * @param  valores  Array de valores.
 * @param  n        Número de elementos.
 * @return Máximo, ou 0.0 se n == 0.
 */
double calcular_maximo(const double *valores, size_t n);


/* =========================================================================
 * Funções de alto nível
 * ========================================================================= */

/**
 * @brief  Extrai os valores de CO válidos da colecção e calcula todas
 *         as estatísticas de uma só vez.
 * @param  col   Colecção de leituras.
 * @param  stats Estrutura de saída com os resultados.
 * @return 0 em caso de sucesso, -1 se não houver valores válidos ou
 *         se a alocação interna falhar.
 */
int calcular_estatisticas(const ColecaoLeituras *col, EstatisticasCO *stats);

/**
 * @brief  Identifica e imprime os outliers de CO (regra dos 2σ).
 *         Um outlier verifica: CO < (média - 2×σ) ou CO > (média + 2×σ).
 * @param  col    Colecção de leituras.
 * @param  stats  Estatísticas já calculadas (passadas por referência).
 * @return Número de outliers encontrados, ou -1 em erro.
 */
int listar_anomalias(const ColecaoLeituras *col, const EstatisticasCO *stats);

#endif /* ESTATISTICA_H */
