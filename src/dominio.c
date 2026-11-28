/**
 * @file   dominio.c
 * @brief  Implementação do Módulo de Domínio.
 *
 * Gestão do array dinâmico de RegistoAr:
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
int colecao_inicializar(ColecaoRegistos *colecao) {
    if (colecao == NULL) return -1;

    /* Aloca espaço para CAPACIDADE_INICIAL registos */
    colecao->dados = (RegistoAr *) malloc(CAPACIDADE_INICIAL * sizeof(RegistoAr));
    if (colecao->dados == NULL) {
        fprintf(stderr, "[ERRO] Nao foi possivel alocar memoria inicial.\n");
        return -1;
    }

    colecao->tamanho    = 0;
    colecao->capacidade = CAPACIDADE_INICIAL;
    return 0;
}

/* =========================================================================
 * colecao_adicionar
 * ========================================================================= */
int colecao_adicionar(ColecaoRegistos *colecao, RegistoAr registo) {
    if (colecao == NULL) return -1;

    /* Verificar se é necessário expandir a capacidade */
    if (colecao->tamanho >= colecao->capacidade) {
        size_t nova_capacidade = colecao->capacidade * 2;  /* dobra a capacidade */
        RegistoAr *novo_bloco = (RegistoAr *) realloc(colecao->dados,
                                                      nova_capacidade * sizeof(RegistoAr));
        if (novo_bloco == NULL) {
            fprintf(stderr, "[ERRO] Falha ao expandir memoria (realloc).\n");
            return -1;   /* os dados antigos ainda estão válidos */
        }
        colecao->dados      = novo_bloco;
        colecao->capacidade = nova_capacidade;
    }

    /* Classifica o estado de poluição antes de inserir */
    registo.estado = classificar_estado_poluicao(registo.co_gt);

    /* Copia o registo para a próxima posição livre */
    colecao->dados[colecao->tamanho] = registo;
    colecao->tamanho++;

    return 0;
}

/* =========================================================================
 * colecao_destruir
 * ========================================================================= */
void colecao_destruir(ColecaoRegistos *colecao) {
    if (colecao == NULL) return;

    free(colecao->dados);     /* liberta o bloco de memória */
    colecao->dados      = NULL;
    colecao->tamanho    = 0;
    colecao->capacidade = 0;
}

/* =========================================================================
 * classificar_estado_poluicao
 * ========================================================================= */
EstadoPoluicao classificar_estado_poluicao(double co_gt) {
    /* Sensor com falha ou dado em falta */
    if (co_gt <= VALOR_INVALIDO) {
        return ESTADO_INVALIDO;
    }

    /* Limites baseados na escala de qualidade do ar para CO */
    if (co_gt < 2.0) return ESTADO_SEGURO;
    if (co_gt < 5.0) return ESTADO_ALERTA;
    return ESTADO_PERIGO;
}

/* =========================================================================
 * estado_para_string
 * ========================================================================= */
const char *estado_para_string(EstadoPoluicao estado) {
    switch (estado) {
        case ESTADO_SEGURO:   return "Seguro";
        case ESTADO_ALERTA:   return "Alerta";
        case ESTADO_PERIGO:   return "Perigo";
        case ESTADO_INVALIDO: return "Invalido (-200)";
        default:              return "Desconhecido";
    }
}
