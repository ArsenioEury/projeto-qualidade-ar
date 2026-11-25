/**
 * @file   interface.c
 * @brief  Implementação do Módulo de Interface.
 *
 * Toda a interação com o utilizador está centralizada aqui:
 *   - Menu principal com 5 opções + sair
 *   - Leitura segura de inteiros e strings do stdin
 *   - Formatação de tabelas e resultados no terminal
 *   - Validação de entradas manuais
 */

#include "interface.h"
#include "persistencia.h"
#include "estatistica.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* =========================================================================
 * Constantes internas da interface
 * ========================================================================= */

/** Largura da linha decorativa. */
#define LARGURA_LINHA  65

/* =========================================================================
 * Funções utilitárias internas
 * ========================================================================= */

/** Imprime uma linha horizontal de '=' com LARGURA_LINHA caracteres. */
static void imprimir_linha(void) {
    for (int i = 0; i < LARGURA_LINHA; i++) putchar('=');
    putchar('\n');
}

/** Imprime uma linha horizontal de '-' com LARGURA_LINHA caracteres. */
static void imprimir_sublinha(void) {
    for (int i = 0; i < LARGURA_LINHA; i++) putchar('-');
    putchar('\n');
}

/**
 * @brief  Lê uma linha inteira do stdin de forma segura.
 *         Remove '\n' e '\r' do fim. Devolve 0 em sucesso, -1 em erro.
 */
static int ler_linha(char *buffer, size_t tamanho) {
    if (fgets(buffer, (int) tamanho, stdin) == NULL) return -1;
    size_t len = strlen(buffer);
    while (len > 0 && (buffer[len-1] == '\n' || buffer[len-1] == '\r')) {
        buffer[--len] = '\0';
    }
    return 0;
}

/**
 * @brief  Lê um inteiro do stdin; repete até o utilizador introduzir
 *         um número válido dentro de [min, max].
 */
static int ler_inteiro(const char *prompt, int min, int max) {
    char buffer[64];
    int  valor;
    while (1) {
        printf("%s", prompt);
        if (ler_linha(buffer, sizeof(buffer)) == 0 &&
            sscanf(buffer, "%d", &valor) == 1 &&
            valor >= min && valor <= max) {
            return valor;
        }
        printf("  [!] Entrada inválida. Introduza um número entre %d e %d.\n",
               min, max);
    }
}

/**
 * @brief  Lê um double do stdin; repete até o utilizador introduzir
 *         um número real válido.
 */
static double ler_double(const char *prompt) {
    char   buffer[64];
    double valor;
    while (1) {
        printf("%s", prompt);
        if (ler_linha(buffer, sizeof(buffer)) == 0) {
            /* Aceitar vírgula como separador decimal */
            for (int i = 0; buffer[i]; i++) {
                if (buffer[i] == ',') buffer[i] = '.';
            }
            if (sscanf(buffer, "%lf", &valor) == 1) return valor;
        }
        printf("  [!] Entrada inválida. Introduza um número real (ex.: 2.5 ou 2,5).\n");
    }
}

/* =========================================================================
 * limpar_ecra
 * ========================================================================= */
void limpar_ecra(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* =========================================================================
 * pausar
 * ========================================================================= */
void pausar(void) {
    printf("\n  Prima ENTER para continuar...");
    /* Consumir resto da linha (pode haver '\n' pendente no buffer) */
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* =========================================================================
 * mostrar_cabecalho
 * ========================================================================= */
void mostrar_cabecalho(void) {
    imprimir_linha();
    printf("        SISTEMA DE ANALISE DE QUALIDADE DO AR\n");
    printf("        Dataset: Air Quality UCI (2004-2005)\n");
    imprimir_linha();
    printf("\n");
}

/* =========================================================================
 * mostrar_menu_principal
 * ========================================================================= */
int mostrar_menu_principal(void) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  MENU PRINCIPAL\n");
    imprimir_sublinha();
    printf("  1. Carregar dataset do ficheiro CSV\n");
    printf("  2. Mostrar estatisticas gerais de CO\n");
    printf("  3. Detectar e listar anomalias (outliers)\n");
    printf("  4. Exportar relatorio de anomalias\n");
    printf("  5. Adicionar nova leitura manualmente\n");
    printf("  0. Sair\n");
    imprimir_sublinha();

    return ler_inteiro("  Opcao: ", 0, 5);
}

/* =========================================================================
 * menu_carregar_dataset
 * ========================================================================= */
void menu_carregar_dataset(ColecaoLeituras *col) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  OPCAO 1 -- CARREGAR DATASET\n");
    imprimir_sublinha();

    /* Se já houver dados, perguntar se o utilizador quer recarregar */
    if (col->tamanho > 0) {
        printf("  [!] Já existem %zu registos carregados.\n", col->tamanho);
        int resposta = ler_inteiro("  Recarregar e substituir os dados actuais? (1=Sim / 0=Nao): ", 0, 1);
        if (resposta == 0) {
            printf("  Operacao cancelada.\n");
            pausar();
            return;
        }
        /* Destruir dados anteriores e reinicializar */
        colecao_destruir(col);
        if (colecao_inicializar(col) != 0) {
            printf("  [ERRO] Falha ao reinicializar a coleccao.\n");
            pausar();
            return;
        }
    }

    printf("\n  A carregar '%s'...\n\n", CAMINHO_CSV);

    int resultado = carregar_csv(CAMINHO_CSV, col);

    if (resultado < 0) {
        printf("  [ERRO] Nao foi possivel abrir o ficheiro.\n");
        printf("  Verifique se '%s' existe no directorio do programa.\n",
               CAMINHO_CSV);
    } else {
        imprimir_sublinha();
        printf("  Registos carregados com sucesso : %d\n", resultado);
        printf("  Registos totais na coleccao     : %zu\n", col->tamanho);
        imprimir_sublinha();

        /* Apresentar amostra das primeiras 5 leituras */
        size_t amostra = col->tamanho < 5 ? col->tamanho : 5;
        printf("\n  Primeiras %zu leituras:\n", amostra);
        printf("  %-12s  %-10s  %10s  %s\n",
               "Data", "Hora", "CO (mg/m3)", "Nivel");
        printf("  %-12s  %-10s  %10s  %s\n",
               "------------", "----------", "----------", "----------");
        for (size_t i = 0; i < amostra; i++) {
            const Leitura *l = &col->dados[i];
            if (l->co_gt > VALOR_INVALIDO) {
                printf("  %-12s  %-10s  %10.4f  %s\n",
                       l->data, l->hora, l->co_gt,
                       nivel_para_string(l->nivel));
            } else {
                printf("  %-12s  %-10s  %10s  %s\n",
                       l->data, l->hora, "INVALIDO",
                       nivel_para_string(l->nivel));
            }
        }
    }

    pausar();
}

/* =========================================================================
 * menu_mostrar_estatisticas
 * ========================================================================= */
void menu_mostrar_estatisticas(const ColecaoLeituras *col,
                               EstatisticasCO        *stats) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  OPCAO 2 -- ESTATISTICAS GERAIS DE CO\n");
    imprimir_sublinha();

    if (col->tamanho == 0) {
        printf("  [!] Nenhum dado carregado. Use a opcao 1 primeiro.\n");
        pausar();
        return;
    }

    printf("  A calcular estatisticas...\n\n");

    if (calcular_estatisticas(col, stats) != 0) {
        printf("  [ERRO] Nao foi possivel calcular as estatisticas.\n");
        pausar();
        return;
    }

    imprimir_sublinha();
    printf("  RESULTADOS PARA CO(GT) [mg/m3]\n");
    imprimir_sublinha();
    printf("  %-22s : %10.4f\n", "Media",         stats->media);
    printf("  %-22s : %10.4f\n", "Mediana",        stats->mediana);
    printf("  %-22s : %10.4f\n", "Moda",           stats->moda);
    printf("  %-22s : %10.4f\n", "Desvio Padrao",  stats->desvio_padrao);
    printf("  %-22s : %10.4f\n", "Minimo",         stats->minimo);
    printf("  %-22s : %10.4f\n", "Maximo",         stats->maximo);
    imprimir_sublinha();
    printf("  Registos totais     : %zu\n", col->tamanho);
    printf("  Registos validos    : %zu\n", stats->n_validos);
    printf("  Registos invalidos  : %zu\n", col->tamanho - stats->n_validos);
    imprimir_sublinha();

    /* Distribuição por nível de poluição */
    size_t contagem[5] = {0, 0, 0, 0, 0};
    for (size_t i = 0; i < col->tamanho; i++) {
        int nivel = (int) col->dados[i].nivel;
        if (nivel >= 0 && nivel <= 4) contagem[nivel]++;
    }
    printf("\n  DISTRIBUICAO POR NIVEL DE POLUICAO:\n");
    printf("  %-20s : %zu registos\n", nivel_para_string(POLUICAO_BOA),        contagem[POLUICAO_BOA]);
    printf("  %-20s : %zu registos\n", nivel_para_string(POLUICAO_MODERADA),    contagem[POLUICAO_MODERADA]);
    printf("  %-20s : %zu registos\n", nivel_para_string(POLUICAO_ELEVADA),     contagem[POLUICAO_ELEVADA]);
    printf("  %-20s : %zu registos\n", nivel_para_string(POLUICAO_MUITO_ALTA),  contagem[POLUICAO_MUITO_ALTA]);
    printf("  %-20s : %zu registos\n", nivel_para_string(POLUICAO_INVALIDA),    contagem[POLUICAO_INVALIDA]);

    pausar();
}

/* =========================================================================
 * menu_listar_anomalias
 * ========================================================================= */
void menu_listar_anomalias(const ColecaoLeituras *col,
                           const EstatisticasCO  *stats) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  OPCAO 3 -- ANOMALIAS DE CO (OUTLIERS)\n");
    imprimir_sublinha();

    if (col->tamanho == 0) {
        printf("  [!] Nenhum dado carregado. Use a opcao 1 primeiro.\n");
        pausar();
        return;
    }

    /* Verificar se as estatísticas já foram calculadas */
    if (stats->n_validos == 0) {
        printf("  [!] As estatisticas ainda nao foram calculadas.\n");
        printf("      Por favor, execute a opcao 2 primeiro.\n");
        pausar();
        return;
    }

    printf("  Criterio: CO fora do intervalo [media +/- 2 x desvio_padrao]\n");
    printf("  Media: %.4f | Desvio Padrao: %.4f\n\n",
           stats->media, stats->desvio_padrao);

    int n = listar_anomalias(col, stats);
    if (n >= 0) {
        printf("\n");
        imprimir_sublinha();
        printf("  Total de anomalias encontradas: %d\n", n);
        imprimir_sublinha();
    }

    pausar();
}

/* =========================================================================
 * menu_exportar_relatorio
 * ========================================================================= */
void menu_exportar_relatorio(const ColecaoLeituras *col,
                             const EstatisticasCO  *stats) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  OPCAO 4 -- EXPORTAR RELATORIO DE ANOMALIAS\n");
    imprimir_sublinha();

    if (col->tamanho == 0) {
        printf("  [!] Nenhum dado carregado. Use a opcao 1 primeiro.\n");
        pausar();
        return;
    }

    if (stats->n_validos == 0) {
        printf("  [!] As estatisticas ainda nao foram calculadas.\n");
        printf("      Por favor, execute a opcao 2 primeiro.\n");
        pausar();
        return;
    }

    printf("  Destino: '%s'\n\n", CAMINHO_RELATORIO);

    if (exportar_relatorio(CAMINHO_RELATORIO, col, stats) == 0) {
        printf("  Relatorio exportado com sucesso!\n");
        printf("  Ficheiro guardado em: %s\n", CAMINHO_RELATORIO);
    } else {
        printf("  [ERRO] Nao foi possivel criar o ficheiro de relatorio.\n");
    }

    pausar();
}

/* =========================================================================
 * menu_adicionar_leitura
 * ========================================================================= */
void menu_adicionar_leitura(ColecaoLeituras *col) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  OPCAO 5 -- ADICIONAR NOVA LEITURA MANUAL\n");
    imprimir_sublinha();
    printf("  Preencha os campos seguintes. Para sensores, use -200 se nao\n");
    printf("  tiver o valor (medição em falta).\n\n");

    Leitura l;
    memset(&l, 0, sizeof(Leitura));

    /* ---- Data ---- */
    char buffer[64];
    printf("  Data (DD/MM/AAAA) : ");
    ler_linha(buffer, sizeof(buffer));
    if (strlen(buffer) == 0) {
        strcpy(buffer, "00/00/0000");
    }
    strncpy(l.data, buffer, TAM_DATA - 1);
    l.data[TAM_DATA - 1] = '\0';

    /* ---- Hora ---- */
    printf("  Hora (HH.MM.SS)   : ");
    ler_linha(buffer, sizeof(buffer));
    if (strlen(buffer) == 0) {
        strcpy(buffer, "00.00.00");
    }
    strncpy(l.hora, buffer, TAM_HORA - 1);
    l.hora[TAM_HORA - 1] = '\0';

    /* ---- Sensores de referência ---- */
    l.co_gt       = ler_double("  CO(GT)  [mg/m3, -200 se invalido] : ");
    l.c6h6_gt     = ler_double("  C6H6(GT) [ug/m3]                  : ");
    l.nox_gt      = ler_double("  NOx(GT) [ppb]                     : ");
    l.no2_gt      = ler_double("  NO2(GT) [ug/m3]                   : ");

    /* ---- Sensores electroquímicos ---- */
    l.pt08_s1_co   = ler_inteiro("  PT08.S1 (CO sensor)               : ", -200, 9999);
    l.pt08_s2_nmhc = ler_inteiro("  PT08.S2 (NMHC sensor)             : ", -200, 9999);
    l.pt08_s3_nox  = ler_inteiro("  PT08.S3 (NOx sensor)              : ", -200, 9999);
    l.pt08_s4_no2  = ler_inteiro("  PT08.S4 (NO2 sensor)              : ", -200, 9999);
    l.pt08_s5_o3   = ler_inteiro("  PT08.S5 (O3 sensor)               : ", -200, 9999);

    /* ---- Variáveis ambientais ---- */
    l.nmhc_gt      = ler_inteiro("  NMHC(GT) [ug/m3, -200 se invalido]: ", -200, 9999);
    l.temperatura  = ler_double("  Temperatura [graus C]              : ");
    l.humidade_rel = ler_double("  Humidade relativa [%]              : ");
    l.humidade_abs = ler_double("  Humidade absoluta [g/m3]           : ");

    /* Adicionar à colecção */
    if (colecao_adicionar(col, l) == 0) {
        printf("\n  Leitura adicionada com sucesso!\n");
        printf("  Nivel de poluicao classificado: %s\n",
               nivel_para_string(col->dados[col->tamanho - 1].nivel));
        printf("  Total de registos agora: %zu\n", col->tamanho);
    } else {
        printf("\n  [ERRO] Nao foi possivel adicionar a leitura (memoria insuficiente).\n");
    }

    pausar();
}

/* =========================================================================
 * executar_menu
 * Loop principal: repete até opção 0.
 * ========================================================================= */
void executar_menu(ColecaoLeituras *col) {
    EstatisticasCO stats;
    memset(&stats, 0, sizeof(EstatisticasCO));

    int opcao;
    do {
        opcao = mostrar_menu_principal();

        switch (opcao) {
            case 1:
                menu_carregar_dataset(col);
                /* Invalidar estatísticas anteriores após novo carregamento */
                memset(&stats, 0, sizeof(EstatisticasCO));
                break;

            case 2:
                menu_mostrar_estatisticas(col, &stats);
                break;

            case 3:
                menu_listar_anomalias(col, &stats);
                break;

            case 4:
                menu_exportar_relatorio(col, &stats);
                break;

            case 5:
                menu_adicionar_leitura(col);
                /* Estatísticas invalidadas após adicionar novo registo */
                memset(&stats, 0, sizeof(EstatisticasCO));
                break;

            case 0:
                limpar_ecra();
                mostrar_cabecalho();
                printf("  A terminar o programa...\n");
                printf("  Memoria libertada. Ate breve!\n\n");
                imprimir_linha();
                break;

            default:
                /* Nunca atingido graças ao ler_inteiro com [0,5] */
                break;
        }
    } while (opcao != 0);
}
