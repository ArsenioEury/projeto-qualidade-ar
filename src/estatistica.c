/**
 * @file   estatistica.c
 * @brief  Implementação do Módulo de Estatística.
 *
 * Cálculos sobre os valores válidos (> VALOR_INVALIDO) do sensor escolhido:
 *   - Média aritmética
 *   - Mediana (via ordenação de cópia)
 *   - Moda   (arredondamento a 1 casa decimal)
 *   - Moda inteira (arredondamento ao inteiro mais próximo)
 *   - Moda do estado de poluição (Seguro, Alerta, Perigo)
 *   - Desvio padrão amostral
 *   - Mínimo e Máximo
 *   - Deteção de outliers (regra de 2 desvios padrão)
 *
 * Requer ligação com -lm.
 */

#include "estatistica.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* =========================================================================
 * Funções auxiliares (internas): comparadores para qsort
 * ========================================================================= */
static int comparar_double(const void *a, const void *b) {
    double da = *(const double *) a;
    double db = *(const double *) b;
    if (da < db) return -1;
    if (da > db) return  1;
    return 0;
}

static int comparar_int(const void *a, const void *b) {
    int ia = *(const int *) a;
    int ib = *(const int *) b;
    if (ia < ib) return -1;
    if (ia > ib) return  1;
    return 0;
}

/* =========================================================================
 * sensor_para_string / obter_valor_sensor
 * ========================================================================= */
const char *sensor_para_string(TipoSensor sensor) {
    switch (sensor) {
        case SENSOR_TEMPERATURA: return "Temperatura (C)";
        case SENSOR_CO:          return "CO (mg/m3)";
        case SENSOR_NOX:         return "NOx (ppb)";
        default:                 return "Sensor Desconhecido";
    }
}

double obter_valor_sensor(const RegistoAr *registo, TipoSensor sensor) {
    if (registo == NULL) return VALOR_INVALIDO;

    switch (sensor) {
        case SENSOR_TEMPERATURA: return registo->temperatura;
        case SENSOR_CO:          return registo->co_gt;
        case SENSOR_NOX:         return registo->nox_gt;
        default:                 return VALOR_INVALIDO;
    }
}

/* =========================================================================
 * calcular_media
 * ========================================================================= */
double calcular_media(const double *valores, size_t n) {
    if (valores == NULL || n == 0) return 0.0;

    double soma = 0.0;
    for (size_t i = 0; i < n; i++) {
        soma += valores[i];
    }
    return soma / (double) n;
}

/* =========================================================================
 * calcular_mediana
 * Ordena uma cópia local — o array original não é alterado.
 * ========================================================================= */
double calcular_mediana(const double *valores, size_t n) {
    if (valores == NULL || n == 0) return 0.0;

    /* Duplicar array para não alterar o original */
    double *copia = (double *) malloc(n * sizeof(double));
    if (copia == NULL) {
        fprintf(stderr, "[ERRO] Memória insuficiente para calcular mediana.\n");
        return 0.0;
    }
    memcpy(copia, valores, n * sizeof(double));

    /* Ordenar a cópia */
    qsort(copia, n, sizeof(double), comparar_double);

    double mediana;
    if (n % 2 == 1) {
        /* Número ímpar: elemento central */
        mediana = copia[n / 2];
    } else {
        /* Número par: média dos dois elementos centrais */
        mediana = (copia[n / 2 - 1] + copia[n / 2]) / 2.0;
    }

    free(copia);
    return mediana;
}

/* =========================================================================
 * calcular_moda
 * Arredonda cada valor a 1 casa decimal antes de contar frequências.
 * Em caso de empate, devolve o valor de maior frequência encontrado primeiro.
 * ========================================================================= */
double calcular_moda(const double *valores, size_t n) {
    if (valores == NULL || n == 0) return 0.0;

    /* Usamos uma cópia arredondada a 1 casa decimal */
    double *arred = (double *) malloc(n * sizeof(double));
    if (arred == NULL) {
        fprintf(stderr, "[ERRO] Memória insuficiente para calcular moda.\n");
        return 0.0;
    }
    for (size_t i = 0; i < n; i++) {
        /* round(x * 10) / 10 arredonda a 1 casa decimal */
        arred[i] = round(valores[i] * 10.0) / 10.0;
    }

    /* Percorre todos os pares para encontrar a maior frequência */
    double moda        = arred[0];
    size_t max_contagem = 1;

    for (size_t i = 0; i < n; i++) {
        size_t contagem = 0;
        for (size_t j = 0; j < n; j++) {
            /* Comparação com tolerância para doubles arredondados */
            if (fabs(arred[j] - arred[i]) < 1e-9) {
                contagem++;
            }
        }
        if (contagem > max_contagem) {
            max_contagem = contagem;
            moda         = arred[i];
        }
    }

    free(arred);
    return moda;
}

/* =========================================================================
 * calcular_moda_inteira
 * Arredonda cada valor ao inteiro mais próximo, ordena uma cópia e
 * encontra o inteiro mais frequente em O(n log n).
 * ========================================================================= */
int calcular_moda_inteira(const double *valores, size_t n) {
    if (valores == NULL || n == 0) return 0;

    int *arred = (int *) malloc(n * sizeof(int));
    if (arred == NULL) {
        fprintf(stderr, "[ERRO] Memória insuficiente para calcular moda inteira.\n");
        return 0;
    }

    for (size_t i = 0; i < n; i++) {
        arred[i] = (int) lround(valores[i]);
    }

    qsort(arred, n, sizeof(int), comparar_int);

    int    moda_inteira = arred[0];
    size_t max_contagem = 1;
    size_t contagem     = 1;

    for (size_t i = 1; i < n; i++) {
        if (arred[i] == arred[i - 1]) {
            contagem++;
        } else {
            if (contagem > max_contagem) {
                max_contagem = contagem;
                moda_inteira = arred[i - 1];
            }
            contagem = 1;
        }
    }

    if (contagem > max_contagem) {
        moda_inteira = arred[n - 1];
    }

    free(arred);
    return moda_inteira;
}

/* =========================================================================
 * calcular_moda_estado
 * Determina o estado de poluição mais frequente (Seguro, Alerta ou Perigo).
 * ========================================================================= */
EstadoPoluicao calcular_moda_estado(const ColecaoRegistos *colecao) {
    if (colecao == NULL || colecao->tamanho == 0) return ESTADO_INVALIDO;

    size_t contagem[3] = {0, 0, 0}; /* Seguro, Alerta, Perigo */

    for (size_t i = 0; i < colecao->tamanho; i++) {
        EstadoPoluicao est = colecao->dados[i].estado;
        if (est == ESTADO_SEGURO || est == ESTADO_ALERTA || est == ESTADO_PERIGO) {
            contagem[est]++;
        }
    }

    if (contagem[ESTADO_SEGURO] == 0 &&
        contagem[ESTADO_ALERTA] == 0 &&
        contagem[ESTADO_PERIGO] == 0) {
        return ESTADO_INVALIDO;
    }

    EstadoPoluicao moda_est = ESTADO_SEGURO;
    size_t max_c = contagem[ESTADO_SEGURO];

    if (contagem[ESTADO_ALERTA] > max_c) {
        max_c    = contagem[ESTADO_ALERTA];
        moda_est = ESTADO_ALERTA;
    }
    if (contagem[ESTADO_PERIGO] > max_c) {
        moda_est = ESTADO_PERIGO;
    }

    return moda_est;
}

/* =========================================================================
 * calcular_desvio_padrao
 * Desvio padrão amostral: divisão por (n-1) — estimativa não enviesada.
 * ========================================================================= */
double calcular_desvio_padrao(const double *valores, size_t n) {
    if (valores == NULL || n < 2) return 0.0;

    double media = calcular_media(valores, n);
    double soma_quadrados = 0.0;

    for (size_t i = 0; i < n; i++) {
        double diferenca = valores[i] - media;
        soma_quadrados += diferenca * diferenca;
    }

    /* Divisão por (n-1) para desvio amostral */
    return sqrt(soma_quadrados / (double)(n - 1));
}

/* =========================================================================
 * calcular_minimo
 * ========================================================================= */
double calcular_minimo(const double *valores, size_t n) {
    if (valores == NULL || n == 0) return 0.0;

    double minimo = valores[0];
    for (size_t i = 1; i < n; i++) {
        if (valores[i] < minimo) {
            minimo = valores[i];
        }
    }
    return minimo;
}

/* =========================================================================
 * calcular_maximo
 * ========================================================================= */
double calcular_maximo(const double *valores, size_t n) {
    if (valores == NULL || n == 0) return 0.0;

    double maximo = valores[0];
    for (size_t i = 1; i < n; i++) {
        if (valores[i] > maximo) {
            maximo = valores[i];
        }
    }
    return maximo;
}

/* =========================================================================
 * calcular_estatisticas
 * Função de alto nível: extrai valores válidos do sensor e calcula tudo.
 * ========================================================================= */
int calcular_estatisticas(const ColecaoRegistos *colecao,
                          TipoSensor             sensor,
                          EstatisticasSensor    *stats) {
    if (colecao == NULL || stats == NULL) return -1;

    /* Contar quantos registos têm valor válido para o sensor */
    size_t n_validos = 0;
    for (size_t i = 0; i < colecao->tamanho; i++) {
        if (obter_valor_sensor(&colecao->dados[i], sensor) > VALOR_INVALIDO) {
            n_validos++;
        }
    }

    if (n_validos == 0) {
        fprintf(stderr, "[AVISO] Nenhum valor valido encontrado para %s.\n",
                sensor_para_string(sensor));
        return -1;
    }

    /* Alocar array temporário apenas com os valores válidos */
    double *validos = (double *) malloc(n_validos * sizeof(double));
    if (validos == NULL) {
        fprintf(stderr, "[ERRO] Memoria insuficiente para estatisticas.\n");
        return -1;
    }

    size_t idx = 0;
    for (size_t i = 0; i < colecao->tamanho; i++) {
        double val = obter_valor_sensor(&colecao->dados[i], sensor);
        if (val > VALOR_INVALIDO) {
            validos[idx++] = val;
        }
    }

    /* Calcular cada estatística */
    stats->n_validos     = n_validos;
    stats->media         = calcular_media(validos, n_validos);
    stats->mediana       = calcular_mediana(validos, n_validos);
    stats->moda          = calcular_moda(validos, n_validos);
    stats->moda_inteira  = calcular_moda_inteira(validos, n_validos);
    stats->moda_estado   = calcular_moda_estado(colecao);
    stats->desvio_padrao = calcular_desvio_padrao(validos, n_validos);
    stats->minimo        = calcular_minimo(validos, n_validos);
    stats->maximo        = calcular_maximo(validos, n_validos);

    free(validos);
    return 0;
}

/* =========================================================================
 * listar_anomalias
 * Regra: outlier se valor < (media - 2*sigma) ou valor > (media + 2*sigma)
 * ========================================================================= */
int listar_anomalias(const ColecaoRegistos    *colecao,
                     TipoSensor                sensor,
                     const EstatisticasSensor *stats) {
    if (colecao == NULL || stats == NULL) return -1;

    double limite_inf = stats->media - 2.0 * stats->desvio_padrao;
    double limite_sup = stats->media + 2.0 * stats->desvio_padrao;
    int    n_anomalias = 0;
    const char *nome_sensor = sensor_para_string(sensor);

    printf("\n  Sensor          : %s\n", nome_sensor);
    printf("  Limite inferior : %.4f\n", limite_inf);
    printf("  Limite superior : %.4f\n\n", limite_sup);
    printf("  %-12s  %-10s  %-16s  %s\n",
           "Data", "Hora", nome_sensor, "Estado (CO)");
    printf("  %-12s  %-10s  %-16s  %s\n",
           "------------", "----------", "----------------", "-------------");

    for (size_t i = 0; i < colecao->tamanho; i++) {
        const RegistoAr *r = &colecao->dados[i];
        double val = obter_valor_sensor(r, sensor);

        /* Ignorar valores inválidos */
        if (val <= VALOR_INVALIDO) continue;

        if (val < limite_inf || val > limite_sup) {
            printf("  %-12s  %-10s  %16.4f  %s\n",
                   r->data, r->hora, val,
                   estado_para_string(r->estado));
            n_anomalias++;
        }
    }

    if (n_anomalias == 0) {
        printf("  (Nenhuma anomalia detectada com os dados actuais.)\n");
    }

    return n_anomalias;
}
