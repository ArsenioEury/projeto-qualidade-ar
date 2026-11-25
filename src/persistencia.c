/**
 * @file   persistencia.c
 * @brief  Implementação do Módulo de Persistência.
 *
 * Leitura do CSV (AirQualityUCI):
 *   - Separador de campos: ';'
 *   - Separador decimal europeu: ',' substituído por '.' antes de sscanf
 *   - Primeira linha é o cabeçalho — ignorada
 *   - Linhas com menos de 15 campos são descartadas
 *   - Linhas em que data ou hora estejam vazias são descartadas
 *     (ex.: as 114 linhas finais do dataset que contêm apenas ';;;...')
 *   - Duas colunas vazias no final de cada linha são ignoradas
 *   - Valores -200 (sensor com falha) são preservados na struct mas
 *     excluídos de todos os cálculos estatísticos (ver estatistica.c)
 *
 * Exportação de relatório de anomalias para ficheiro .txt.
 */

#include "persistencia.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

/* =========================================================================
 * Constantes internas
 * ========================================================================= */

/** Tamanho máximo de uma linha do CSV (suficiente para o dataset UCI). */
#define TAM_LINHA_CSV  512

/* =========================================================================
 * Função auxiliar (interna): substitui vírgulas por pontos na string.
 * O formato europeu do CSV usa ',' como separador decimal.
 * ========================================================================= */
static void normalizar_decimal(char *str) {
    if (str == NULL) return;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] == ',') str[i] = '.';
    }
}

/* =========================================================================
 * Função auxiliar (interna): remove '\r' e '\n' do fim de uma string.
 * ========================================================================= */
static void remover_newline(char *str) {
    if (str == NULL) return;
    size_t len = strlen(str);
    while (len > 0 && (str[len - 1] == '\r' || str[len - 1] == '\n')) {
        str[--len] = '\0';
    }
}

/* =========================================================================
 * carregar_csv
 * ========================================================================= */
int carregar_csv(const char *caminho, ColecaoLeituras *col) {
    if (caminho == NULL || col == NULL) return -1;

    FILE *ficheiro = fopen(caminho, "r");
    if (ficheiro == NULL) {
        fprintf(stderr, "[ERRO] Não foi possível abrir o ficheiro: %s\n", caminho);
        return -1;
    }

    char linha[TAM_LINHA_CSV];
    int  registos_carregados = 0;
    int  primeira_linha      = 1;   /* flag para ignorar o cabeçalho */

    while (fgets(linha, sizeof(linha), ficheiro) != NULL) {

        /* Ignorar o cabeçalho */
        if (primeira_linha) {
            primeira_linha = 0;
            continue;
        }

        remover_newline(linha);

        /* Ignorar linhas completamente vazias (ex.: fim do ficheiro) */
        if (strlen(linha) < 3) continue;

        /* Tokenizar com ';' como separador.
         * Percorrer a linha e dividir substituindo ';' por '\0'.
         * Compatível com Windows (sem strsep).
         */
        char *tokens[16];
        int   n_tokens = 0;
        size_t linha_len = strlen(linha);

        char *inicio = linha;
        for (size_t k = 0; k <= linha_len && n_tokens < 16; k++) {
            if (linha[k] == ';' || linha[k] == '\0') {
                tokens[n_tokens++] = inicio;
                linha[k] = '\0';        /* terminar o token corrente */
                inicio = &linha[k + 1]; /* próximo token começa a seguir */
            }
        }

        /* O dataset tem 15 colunas úteis + 2 colunas vazias no fim
         * Verificar mínimo de 15 campos */
        if (n_tokens < 15) continue;

        /* Normalizar separador decimal em todos os campos */
        for (int i = 0; i < n_tokens; i++) {
            normalizar_decimal(tokens[i]);
        }

        /* Preencher a estrutura Leitura */
        Leitura l;
        memset(&l, 0, sizeof(Leitura));

        /* Campo 0: Data — rejeitar linhas sem data válida.
         * As 114 linhas vazias do fim do dataset têm tokens[0] == "".
         * Uma data válida tem pelo menos 8 caracteres (DD/MM/AA). */
        if (tokens[0] == NULL || strlen(tokens[0]) < 8) continue;

        /* Campo 1: Hora — rejeitar linhas sem hora válida.
         * Uma hora válida tem pelo menos 7 caracteres (H.MM.SS). */
        if (tokens[1] == NULL || strlen(tokens[1]) < 7) continue;

        strncpy(l.data, tokens[0], TAM_DATA - 1);
        l.data[TAM_DATA - 1] = '\0';

        strncpy(l.hora, tokens[1], TAM_HORA - 1);
        l.hora[TAM_HORA - 1] = '\0';

        /* Campos numéricos — sscanf devolve 0 se o campo estiver vazio */
        /* Campo  2: CO(GT)       — double */
        sscanf(tokens[2],  "%lf", &l.co_gt);

        /* Campo  3: PT08.S1(CO)  — int */
        sscanf(tokens[3],  "%d",  &l.pt08_s1_co);

        /* Campo  4: NMHC(GT)     — int */
        sscanf(tokens[4],  "%d",  &l.nmhc_gt);

        /* Campo  5: C6H6(GT)     — double */
        sscanf(tokens[5],  "%lf", &l.c6h6_gt);

        /* Campo  6: PT08.S2(NMHC)— int */
        sscanf(tokens[6],  "%d",  &l.pt08_s2_nmhc);

        /* Campo  7: NOx(GT)      — double */
        sscanf(tokens[7],  "%lf", &l.nox_gt);

        /* Campo  8: PT08.S3(NOx) — int */
        sscanf(tokens[8],  "%d",  &l.pt08_s3_nox);

        /* Campo  9: NO2(GT)      — double */
        sscanf(tokens[9],  "%lf", &l.no2_gt);

        /* Campo 10: PT08.S4(NO2) — int */
        sscanf(tokens[10], "%d",  &l.pt08_s4_no2);

        /* Campo 11: PT08.S5(O3)  — int */
        sscanf(tokens[11], "%d",  &l.pt08_s5_o3);

        /* Campo 12: T (temperatura)     — double */
        sscanf(tokens[12], "%lf", &l.temperatura);

        /* Campo 13: RH (humidade rel.)  — double */
        sscanf(tokens[13], "%lf", &l.humidade_rel);

        /* Campo 14: AH (humidade abs.)  — double */
        sscanf(tokens[14], "%lf", &l.humidade_abs);

        /* Adicionar à colecção (nível classificado dentro de colecao_adicionar) */
        if (colecao_adicionar(col, l) == 0) {
            registos_carregados++;
        }
    }

    fclose(ficheiro);
    return registos_carregados;
}

/* =========================================================================
 * exportar_relatorio
 * ========================================================================= */
int exportar_relatorio(const char *caminho,
                       const ColecaoLeituras *col,
                       const EstatisticasCO  *stats) {
    if (caminho == NULL || col == NULL || stats == NULL) return -1;

    FILE *ficheiro = fopen(caminho, "w");
    if (ficheiro == NULL) {
        fprintf(stderr, "[ERRO] Não foi possível criar o relatório: %s\n", caminho);
        return -1;
    }

    /* ---- Cabeçalho do relatório ---- */
    time_t agora  = time(NULL);
    char   dt_str[64];
    strftime(dt_str, sizeof(dt_str), "%d/%m/%Y %H:%M:%S", localtime(&agora));

    fprintf(ficheiro,
            "=================================================================\n"
            "       RELATÓRIO DE ANÁLISE DE QUALIDADE DO AR — CO(GT)\n"
            "=================================================================\n"
            "  Gerado em : %s\n"
            "  Ficheiro  : AirQualityUCI.csv\n"
            "-----------------------------------------------------------------\n\n",
            dt_str);

    /* ---- Resumo dos dados ---- */
    fprintf(ficheiro,
            "RESUMO DOS DADOS\n"
            "  Total de registos analisados : %zu\n"
            "  Registos com CO válido       : %zu\n"
            "  Registos com CO inválido (-200): %zu\n\n",
            col->tamanho,
            stats->n_validos,
            col->tamanho - stats->n_validos);

    /* ---- Tabela de estatísticas ---- */
    fprintf(ficheiro,
            "ESTATÍSTICAS DE CO (mg/m³)\n"
            "  %-20s : %10.4f\n"
            "  %-20s : %10.4f\n"
            "  %-20s : %10.4f\n"
            "  %-20s : %10.4f\n"
            "  %-20s : %10.4f\n"
            "  %-20s : %10.4f\n\n",
            "Média",          stats->media,
            "Mediana",        stats->mediana,
            "Moda",           stats->moda,
            "Desvio Padrão",  stats->desvio_padrao,
            "Mínimo",         stats->minimo,
            "Máximo",         stats->maximo);

    /* ---- Anomalias ---- */
    double limite_inf = stats->media - 2.0 * stats->desvio_padrao;
    double limite_sup = stats->media + 2.0 * stats->desvio_padrao;
    int    n_anomalias = 0;

    fprintf(ficheiro,
            "ANOMALIAS (outliers — regra dos 2σ)\n"
            "  Limite inferior : %.4f mg/m³\n"
            "  Limite superior : %.4f mg/m³\n\n"
            "  %-12s  %-10s  %12s  %s\n"
            "  %-12s  %-10s  %12s  %s\n",
            limite_inf, limite_sup,
            "Data", "Hora", "CO (mg/m³)", "Classificação",
            "------------", "----------", "------------", "-------------");

    for (size_t i = 0; i < col->tamanho; i++) {
        const Leitura *l = &col->dados[i];
        if (l->co_gt <= VALOR_INVALIDO) continue;

        if (l->co_gt < limite_inf || l->co_gt > limite_sup) {
            fprintf(ficheiro,
                    "  %-12s  %-10s  %12.4f  %s\n",
                    l->data, l->hora, l->co_gt,
                    nivel_para_string(l->nivel));
            n_anomalias++;
        }
    }

    if (n_anomalias == 0) {
        fprintf(ficheiro,
                "  (Nenhuma anomalia detectada com os dados actuais.)\n");
    }

    fprintf(ficheiro,
            "\n  Total de anomalias : %d\n"
            "\n=================================================================\n"
            "                        FIM DO RELATÓRIO\n"
            "=================================================================\n",
            n_anomalias);

    fclose(ficheiro);
    return 0;
}
