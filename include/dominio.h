/**
 * @file   dominio.h
 * @brief  Módulo de Domínio — define as estruturas de dados centrais
 *         e as regras de negócio do sistema de qualidade do ar.
 *
 * Centraliza todos os tipos (structs, enums, constantes) partilhados
 * pelos restantes módulos do projeto.
 *
 * Dataset: Air Quality UCI — medições horárias de poluentes atmosféricos
 * recolhidas por sensores numa cidade italiana (Mar/2004 – Abr/2005).
 * Formato CSV separado por ';', com vírgula como separador decimal.
 * O valor -200 indica dados em falta / sensor com falha.
 */

#ifndef DOMINIO_H
#define DOMINIO_H

#include <stddef.h>   /* size_t */

/* =========================================================================
 * Constantes globais
 * ========================================================================= */

/** Capacidade inicial do array dinâmico de leituras. */
#define CAPACIDADE_INICIAL   16

/** Caminho padrão para o ficheiro CSV do dataset. */
#define CAMINHO_CSV          "dados/AirQualityUCI.csv"

/** Caminho padrão para o relatório de anomalias exportado. */
#define CAMINHO_RELATORIO    "dados/relatorio_anomalias.txt"

/** Valor sentinela do dataset que indica medição em falta / sensor com falha. */
#define VALOR_INVALIDO       -200.0

/** Comprimento máximo dos campos de data e hora (incluindo '\0'). */
#define TAM_DATA             12
#define TAM_HORA             10


/* =========================================================================
 * Enumeração: NivelPoluicao
 * Classifica a concentração de CO medida pelo sensor de referência.
 * ========================================================================= */
typedef enum {
    POLUICAO_BOA        = 0,  /**< CO < 2.0 mg/m³  — qualidade boa        */
    POLUICAO_MODERADA   = 1,  /**< 2.0 ≤ CO < 5.0  — qualidade moderada   */
    POLUICAO_ELEVADA    = 2,  /**< 5.0 ≤ CO < 10.0 — qualidade elevada     */
    POLUICAO_MUITO_ALTA = 3,  /**< CO ≥ 10.0       — qualidade muito alta  */
    POLUICAO_INVALIDA   = 4   /**< Medição em falta (CO == -200)            */
} NivelPoluicao;


/* =========================================================================
 * Estrutura: Leitura
 * Representa uma linha do dataset — uma medição horária de um sensor.
 * ========================================================================= */
typedef struct {
    char   data[TAM_DATA];   /**< Data da medição  (ex.: "10/03/2004")     */
    char   hora[TAM_HORA];   /**< Hora da medição  (ex.: "18.00.00")       */

    /* --- Sensores de referência analítica (GT = Ground Truth) --- */
    double co_gt;            /**< CO concentração real [mg/m³] (pode ser -200) */
    double c6h6_gt;          /**< Benzeno real [µg/m³]                     */
    double nox_gt;           /**< NOx real [ppb]                           */
    double no2_gt;           /**< NO2 real [µg/m³]                         */

    /* --- Respostas dos sensores electroquímicos (PT08.Sx) --- */
    int    pt08_s1_co;       /**< Sensor S1 — resposta ao CO               */
    int    pt08_s2_nmhc;     /**< Sensor S2 — resposta ao NMHC             */
    int    pt08_s3_nox;      /**< Sensor S3 — resposta ao NOx              */
    int    pt08_s4_no2;      /**< Sensor S4 — resposta ao NO2              */
    int    pt08_s5_o3;       /**< Sensor S5 — resposta ao O3               */

    /* --- Variáveis ambientais --- */
    int    nmhc_gt;          /**< NMHC total real [µg/m³] (frequentemente -200) */
    double temperatura;      /**< Temperatura [°C]                         */
    double humidade_rel;     /**< Humidade relativa [%]                    */
    double humidade_abs;     /**< Humidade absoluta [g/m³]                 */

    /* --- Classificação derivada --- */
    NivelPoluicao nivel;     /**< Nível de poluição calculado              */
} Leitura;


/* =========================================================================
 * Estrutura: ColecaoLeituras
 * Contentor dinâmico de Leitura — cresce com realloc() conforme necessário.
 * ========================================================================= */
typedef struct {
    Leitura *dados;      /**< Apontador para o array dinâmico de leituras */
    size_t   tamanho;    /**< Número de leituras actualmente armazenadas   */
    size_t   capacidade; /**< Capacidade total alocada (slots disponíveis) */
} ColecaoLeituras;


/* =========================================================================
 * Protótipos do módulo de domínio
 * ========================================================================= */

/**
 * @brief  Inicializa uma ColecaoLeituras vazia com capacidade inicial.
 * @param  col  Apontador para a colecção a inicializar.
 * @return 0 em caso de sucesso, -1 se malloc falhar.
 */
int colecao_inicializar(ColecaoLeituras *col);

/**
 * @brief  Adiciona uma leitura à colecção, usando realloc() se necessário.
 * @param  col     Apontador para a colecção destino.
 * @param  leitura Leitura a inserir (copiada por valor).
 * @return 0 em caso de sucesso, -1 se realloc falhar.
 */
int colecao_adicionar(ColecaoLeituras *col, Leitura leitura);

/**
 * @brief  Liberta toda a memória dinâmica associada à colecção.
 *         Após a chamada, col->dados é NULL e os contadores são zero.
 * @param  col  Apontador para a colecção a destruir.
 */
void colecao_destruir(ColecaoLeituras *col);

/**
 * @brief  Classifica o nível de poluição com base no valor de CO.
 * @param  co_gt  Concentração de CO em mg/m³ (ou VALOR_INVALIDO).
 * @return NivelPoluicao correspondente.
 */
NivelPoluicao classificar_nivel(double co_gt);

/**
 * @brief  Converte um NivelPoluicao para uma string descritiva.
 * @param  nivel  Enumerador a converter.
 * @return Apontador para string constante (não modificar).
 */
const char *nivel_para_string(NivelPoluicao nivel);

#endif /* DOMINIO_H */
