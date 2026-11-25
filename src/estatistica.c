/**
 * @file   estatistica.c
 * @brief  Implementação do Módulo de Estatística.
 *
 * Cálculos sobre os valores de CO(GT) válidos (≠ VALOR_INVALIDO):
 *   - Média aritmética
 *   - Mediana (via ordenação de cópia)
 *   - Moda   (arredondamento a 1 casa decimal)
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
 * Função auxiliar (interna): comparar doubles para qsort
 * ========================================================================= */
static int comparar_double(const void *a, const void *b) {
    double da = *(const double *) a;
    double db = *(const double *) b;
    if (da < db) return -1;
    if (da > db) return  1;
    return 0;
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
 * Função de alto nível: extrai CO válidos e calcula tudo.
 * ========================================================================= */
int calcular_estatisticas(const ColecaoLeituras *col, EstatisticasCO *stats) {
    if (col == NULL || stats == NULL) return -1;

    /* Contar quantos registos têm CO válido */
    size_t n_validos = 0;
    for (size_t i = 0; i < col->tamanho; i++) {
        if (col->dados[i].co_gt > VALOR_INVALIDO) {
            n_validos++;
        }
    }

    if (n_validos == 0) {
        fprintf(stderr, "[AVISO] Nenhum valor válido de CO encontrado.\n");
        return -1;
    }

    /* Alocar array temporário apenas com os valores válidos */
    double *co_validos = (double *) malloc(n_validos * sizeof(double));
    if (co_validos == NULL) {
        fprintf(stderr, "[ERRO] Memória insuficiente para estatísticas.\n");
        return -1;
    }

    size_t idx = 0;
    for (size_t i = 0; i < col->tamanho; i++) {
        if (col->dados[i].co_gt > VALOR_INVALIDO) {
            co_validos[idx++] = col->dados[i].co_gt;
        }
    }

    /* Calcular cada estatística */
    stats->n_validos     = n_validos;
    stats->media         = calcular_media(co_validos, n_validos);
    stats->mediana       = calcular_mediana(co_validos, n_validos);
    stats->moda          = calcular_moda(co_validos, n_validos);
    stats->desvio_padrao = calcular_desvio_padrao(co_validos, n_validos);
    stats->minimo        = calcular_minimo(co_validos, n_validos);
    stats->maximo        = calcular_maximo(co_validos, n_validos);

    free(co_validos);
    return 0;
}

/* =========================================================================
 * listar_anomalias
 * Regra: outlier se CO < (media - 2*sigma) ou CO > (media + 2*sigma)
 * ========================================================================= */
int listar_anomalias(const ColecaoLeituras *col, const EstatisticasCO *stats) {
    if (col == NULL || stats == NULL) return -1;

    double limite_inf = stats->media - 2.0 * stats->desvio_padrao;
    double limite_sup = stats->media + 2.0 * stats->desvio_padrao;
    int    n_anomalias = 0;

    printf("\n  Limite inferior : %.4f mg/m3\n", limite_inf);
    printf("  Limite superior : %.4f mg/m3\n\n", limite_sup);
    printf("  %-12s  %-10s  %12s  %s\n",
           "Data", "Hora", "CO (mg/m3)", "Classificacao");
    printf("  %-12s  %-10s  %12s  %s\n",
           "------------", "----------", "------------", "-------------");

    for (size_t i = 0; i < col->tamanho; i++) {
        const Leitura *l = &col->dados[i];

        /* Ignorar valores inválidos */
        if (l->co_gt <= VALOR_INVALIDO) continue;

        if (l->co_gt < limite_inf || l->co_gt > limite_sup) {
            printf("  %-12s  %-10s  %12.4f  %s\n",
                   l->data, l->hora, l->co_gt,
                   nivel_para_string(l->nivel));            n_anomalias++;
        }
    }

    if (n_anomalias == 0) {
        printf("  (Nenhuma anomalia detectada com os dados actuais.)\n");
    }

    return n_anomalias;
}
