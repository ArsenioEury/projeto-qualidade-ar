/**
 * @file   dominio.c
 * @brief  Implementação do Módulo de Domínio.
 *
 * Gestão do array dinâmico de Leitura:
 *   - inicializar com CAPACIDADE_INICIAL slots (malloc)
 *   - adicionar com duplicação de capacidade quando cheio (realloc)
 *   - destruir libertando toda a memória (free)
 *
 * Classificação de poluição baseada no valor de CO (mg/m³).
 */

#include "dominio.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* =========================================================================
 * colecao_inicializar
 * ========================================================================= */
int colecao_inicializar(ColecaoLeituras *col) {
    if (col == NULL) return -1;

    /* Aloca espaço para CAPACIDADE_INICIAL leituras */
    col->dados = (Leitura *) malloc(CAPACIDADE_INICIAL * sizeof(Leitura));
    if (col->dados == NULL) {
        fprintf(stderr, "[ERRO] Não foi possível alocar memória inicial.\n");
        return -1;
    }

    col->tamanho    = 0;
    col->capacidade = CAPACIDADE_INICIAL;
    return 0;
}

/* =========================================================================
 * colecao_adicionar
 * ========================================================================= */
int colecao_adicionar(ColecaoLeituras *col, Leitura leitura) {
    if (col == NULL) return -1;

    /* Verificar se é necessário expandir a capacidade */
    if (col->tamanho >= col->capacidade) {
        size_t nova_capacidade = col->capacidade * 2;  /* dobra a capacidade */
        Leitura *novo_bloco = (Leitura *) realloc(col->dados,
                                                   nova_capacidade * sizeof(Leitura));
        if (novo_bloco == NULL) {
            fprintf(stderr, "[ERRO] Falha ao expandir memória (realloc).\n");
            return -1;   /* os dados antigos ainda estão válidos */
        }
        col->dados      = novo_bloco;
        col->capacidade = nova_capacidade;
    }

    /* Classifica o nível de poluição antes de inserir */
    leitura.nivel = classificar_nivel(leitura.co_gt);

    /* Copia a leitura para a próxima posição livre */
    col->dados[col->tamanho] = leitura;
    col->tamanho++;

    return 0;
}

/* =========================================================================
 * colecao_destruir
 * ========================================================================= */
void colecao_destruir(ColecaoLeituras *col) {
    if (col == NULL) return;

    free(col->dados);     /* liberta o bloco de memória */
    col->dados      = NULL;
    col->tamanho    = 0;
    col->capacidade = 0;
}

/* =========================================================================
 * classificar_nivel
 * ========================================================================= */
NivelPoluicao classificar_nivel(double co_gt) {
    /* Sensor com falha ou dado em falta */
    if (co_gt <= VALOR_INVALIDO) {
        return POLUICAO_INVALIDA;
    }

    /* Limites baseados na escala de qualidade do ar para CO */
    if (co_gt < 2.0)  return POLUICAO_BOA;
    if (co_gt < 5.0)  return POLUICAO_MODERADA;
    if (co_gt < 10.0) return POLUICAO_ELEVADA;
    return POLUICAO_MUITO_ALTA;
}

/* =========================================================================
 * nivel_para_string
 * ========================================================================= */
const char *nivel_para_string(NivelPoluicao nivel) {
    switch (nivel) {
        case POLUICAO_BOA:        return "Boa";
        case POLUICAO_MODERADA:   return "Moderada";
        case POLUICAO_ELEVADA:    return "Elevada";
        case POLUICAO_MUITO_ALTA: return "Muito Alta";
        case POLUICAO_INVALIDA:   return "Inválida (-200)";
        default:                  return "Desconhecida";
    }
}
