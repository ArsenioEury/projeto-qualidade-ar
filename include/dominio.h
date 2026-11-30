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

/** Capacidade inicial do array dinâmico de registos. */
#define CAPACIDADE_INICIAL   50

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
 * Enumeração: EstadoPoluicao
 * Classifica a concentração de CO medida pelo sensor de referência.
 * ========================================================================= */
typedef enum {
    ESTADO_SEGURO   = 0,  /**< CO < 2.0 mg/m³         — estado seguro   */
    ESTADO_ALERTA   = 1,  /**< 2.0 <= CO < 5.0 mg/m³  — estado alerta   */
    ESTADO_PERIGO   = 2,  /**< CO >= 5.0 mg/m³        — estado perigo   */
    ESTADO_INVALIDO = 3   /**< Medição em falta (CO <= -200)            */
} EstadoPoluicao;


/* =========================================================================
 * Estrutura: RegistoAr
 * Representa uma linha do dataset — apenas os campos essenciais para análise.
 * ========================================================================= */
typedef struct {
    char           data[TAM_DATA]; /**< Data da medição  (ex.: "10/03/2004")       */
    char           hora[TAM_HORA]; /**< Hora da medição  (ex.: "18.00.00")         */
    double         co_gt;          /**< CO concentração real [mg/m³] (ou -200)     */
    double         nox_gt;         /**< NOx concentração real [ppb]  (ou -200)     */
    double         temperatura;    /**< Temperatura [°C]             (ou -200)     */
    EstadoPoluicao estado;         /**< Estado de poluição calculado (via CO)      */
} RegistoAr;


/* =========================================================================
 * Estrutura: ColecaoRegistos
 * Contentor dinâmico de RegistoAr — cresce com realloc() conforme necessário.
 * ========================================================================= */
typedef struct {
    RegistoAr *dados;      /**< Apontador para o array dinâmico de registos */
    size_t     tamanho;    /**< Número de registos actualmente armazenados  */
    size_t     capacidade; /**< Capacidade total alocada (slots disponíveis) */
} ColecaoRegistos;


/* =========================================================================
 * Protótipos do módulo de domínio
 * ========================================================================= */

/**
 * @brief  Inicializa uma ColecaoRegistos vazia com capacidade inicial.
 * @param  colecao  Apontador para a colecção a inicializar.
 * @return 0 em caso de sucesso, -1 se malloc falhar.
 */
int colecao_inicializar(ColecaoRegistos *colecao);

/**
 * @brief  Adiciona um registo à colecção, usando realloc() se necessário.
 * @param  colecao  Apontador para a colecção destino.
 * @param  registo  Registo a inserir (copiado por valor).
 * @return 0 em caso de sucesso, -1 se realloc falhar.
 */
int colecao_adicionar(ColecaoRegistos *colecao, RegistoAr registo);

/**
 * @brief  Liberta toda a memória dinâmica associada à colecção.
 *         Após a chamada, colecao->dados é NULL e os contadores são zero.
 * @param  colecao  Apontador para a colecção a destruir.
 */
void colecao_destruir(ColecaoRegistos *colecao);

/**
 * @brief  Classifica o estado de poluição com base no valor de CO.
 * @param  co_gt  Concentração de CO em mg/m³ (ou VALOR_INVALIDO).
 * @return EstadoPoluicao correspondente.
 */
EstadoPoluicao classificar_estado_poluicao(double co_gt);

/**
 * @brief  Converte um EstadoPoluicao para uma string descritiva.
 * @param  estado  Enumerador a converter.
 * @return Apontador para string constante (não modificar).
 */
const char *estado_para_string(EstadoPoluicao estado);

#endif /* DOMINIO_H */
