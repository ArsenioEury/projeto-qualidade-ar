/**
 * @file   estatistica.h
 * @brief  Módulo de Estatística — cálculos e análises sobre os sensores do dataset.
 *
 * Todas as funções operam sobre arrays de double extraídos dos registos
 * válidos (> VALOR_INVALIDO) para o sensor seleccionado. Nenhuma função
 * modifica os dados originais.
 *
 * Funções disponíveis:
 *   - Média aritmética
 *   - Mediana (ordena cópia interna — não altera o array original)
 *   - Moda   (arredondada a 1 casa decimal)
 *   - Moda inteira (arredondada ao inteiro mais próximo)
 *   - Moda do estado de poluição (Seguro, Alerta ou Perigo)
 *   - Desvio padrão amostral
 *   - Valor mínimo e máximo
 *   - Deteção de outliers (regra dos 2 desvios padrão)
 */

#ifndef ESTATISTICA_H
#define ESTATISTICA_H

#include "dominio.h"
#include <stddef.h>   /* size_t */

/* =========================================================================
 * Enumeração: TipoSensor
 * Identifica qual variável do dataset será alvo de análise estatística.
 * ========================================================================= */
typedef enum {
    SENSOR_TEMPERATURA = 1,  /**< Temperatura (C)  — campo temperatura */
    SENSOR_CO          = 2,  /**< CO (mg/m3)       — campo co_gt       */
    SENSOR_NOX         = 3   /**< NOx (ppb)        — campo nox_gt      */
} TipoSensor;

/* =========================================================================
 * Estrutura: EstatisticasSensor
 * Agrega todos os resultados estatísticos num único tipo.
 * ========================================================================= */
typedef struct {
    double         media;
    double         mediana;
    double         moda;
    int            moda_inteira;  /**< Moda arredondada ao inteiro mais próximo */
    EstadoPoluicao moda_estado;   /**< Estado de poluição mais frequente        */
    double         desvio_padrao;
    double         minimo;
    double         maximo;
    size_t         n_validos;     /**< Número de amostras válidas usadas        */
} EstatisticasSensor;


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
 * @brief  Calcula a moda inteira de um array de doubles.
 *         Arredonda cada valor válido ao inteiro mais próximo e devolve o mais frequente.
 * @param  valores  Array de valores.
 * @param  n        Número de elementos.
 * @return Moda inteira, ou 0 se n == 0.
 */
int calcular_moda_inteira(const double *valores, size_t n);

/**
 * @brief  Determina qual estado de poluição (Seguro, Alerta ou Perigo)
 *         ocorre com maior frequência nos registos válidos da colecção.
 * @param  colecao  Colecção de registos.
 * @return EstadoPoluicao mais frequente, ou ESTADO_INVALIDO se não houver válidos.
 */
EstadoPoluicao calcular_moda_estado(const ColecaoRegistos *colecao);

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
 * Funções auxiliares e de alto nível
 * ========================================================================= */

/**
 * @brief  Devolve o nome legível do sensor seleccionado.
 * @param  sensor  Tipo de sensor.
 * @return String constante com nome e unidade.
 */
const char *sensor_para_string(TipoSensor sensor);

/**
 * @brief  Extrai o valor numérico correspondente ao sensor de um RegistoAr.
 * @param  registo  Apontador para o registo.
 * @param  sensor   Tipo de sensor.
 * @return Valor do campo correspondente, ou VALOR_INVALIDO se nulo/desconhecido.
 */
double obter_valor_sensor(const RegistoAr *registo, TipoSensor sensor);

/**
 * @brief  Extrai os valores válidos do sensor seleccionado e calcula todas
 *         as estatísticas de uma só vez.
 * @param  colecao  Colecção de registos.
 * @param  sensor   Sensor a analisar.
 * @param  stats    Estrutura de saída com os resultados.
 * @return 0 em caso de sucesso, -1 se não houver valores válidos ou
 *         se a alocação interna falhar.
 */
int calcular_estatisticas(const ColecaoRegistos *colecao,
                          TipoSensor             sensor,
                          EstatisticasSensor    *stats);

/**
 * @brief  Identifica e imprime os outliers do sensor escolhido (regra dos 2σ).
 *         Um outlier verifica: valor < (média - 2×σ) ou valor > (média + 2×σ).
 * @param  colecao  Colecção de registos.
 * @param  sensor   Sensor analisado.
 * @param  stats    Estatísticas já calculadas (passadas por referência).
 * @return Número de outliers encontrados, ou -1 em erro.
 */
int listar_anomalias(const ColecaoRegistos    *colecao,
                     TipoSensor                sensor,
                     const EstatisticasSensor *stats);

#endif /* ESTATISTICA_H */
