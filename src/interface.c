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

/**
 * @brief  Sub-menu validado para escolher qual sensor analisar.
 */
static TipoSensor escolher_sensor(void) {
    printf("\n  Escolha o sensor a analisar:\n");
    printf("    1. Temperatura (C)\n");
    printf("    2. Monoxido de Carbono - CO (mg/m3)\n");
    printf("    3. Oxidos de Azoto - NOx (ppb)\n");
    int escolha = ler_inteiro("  Sensor [1-3]: ", 1, 3);
    return (TipoSensor) escolha;
}

/**
 * @brief  Lê um caminho de ficheiro do utilizador ou usa o padrão se premir ENTER.
 */
static void ler_caminho_ficheiro(const char *prompt,
                                 const char *padrao,
                                 char       *destino,
                                 size_t      tamanho) {
    printf("%s [ENTER para '%s']: ", prompt, padrao);
    if (ler_linha(destino, tamanho) != 0 || strlen(destino) == 0) {
        strncpy(destino, padrao, tamanho - 1);
        destino[tamanho - 1] = '\0';
    }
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
int mostrar_menu_principal(const ColecaoRegistos *colecao) {
    size_t n_reg = (colecao != NULL) ? colecao->tamanho    : 0;
    size_t cap   = (colecao != NULL) ? colecao->capacidade : 0;

    limpar_ecra();
    imprimir_linha();
    printf("  ANALISE DE DADOS DE QUALIDADE DO AR (Registos: %zu / Cap: %zu)\n",
           n_reg, cap);
    imprimir_linha();
    printf("\n");
    printf("  MENU PRINCIPAL\n");
    imprimir_sublinha();
    printf("  1. Carregar dataset do ficheiro CSV\n");
    printf("  2. Mostrar estatisticas gerais\n");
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
void menu_carregar_dataset(ColecaoRegistos *colecao) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  OPCAO 1 -- CARREGAR DATASET\n");
    imprimir_sublinha();

    /* Se já houver dados, perguntar se o utilizador quer recarregar */
    if (colecao->tamanho > 0) {
        printf("  [!] Ja existem %zu registos carregados.\n", colecao->tamanho);
        int resposta = ler_inteiro("  Recarregar e substituir os dados actuais? (1=Sim / 0=Nao): ", 0, 1);
        if (resposta == 0) {
            printf("  Operacao cancelada.\n");
            pausar();
            return;
        }
        /* Destruir dados anteriores e reinicializar */
        colecao_destruir(colecao);
        if (colecao_inicializar(colecao) != 0) {
            printf("  [ERRO] Falha ao reinicializar a coleccao.\n");
            pausar();
            return;
        }
    }

    char caminho[256];
    ler_caminho_ficheiro("  Caminho do CSV", CAMINHO_CSV, caminho, sizeof(caminho));

    printf("\n  A carregar '%s'...\n\n", caminho);

    int resultado = carregar_csv(caminho, colecao);

    if (resultado < 0) {
        printf("  [ERRO] Nao foi possivel abrir o ficheiro.\n");
        printf("  Verifique se '%s' existe.\n", caminho);
    } else {
        imprimir_sublinha();
        printf("  Registos carregados com sucesso : %d\n", resultado);
        printf("  Registos totais na coleccao     : %zu (Cap: %zu)\n",
               colecao->tamanho, colecao->capacidade);
        imprimir_sublinha();

        /* Apresentar amostra das primeiras 5 leituras */
        size_t amostra = colecao->tamanho < 5 ? colecao->tamanho : 5;
        printf("\n  Primeiros %zu registos:\n", amostra);
        printf("  %-12s  %-10s  %10s  %s\n",
               "Data", "Hora", "CO (mg/m3)", "Estado");
        printf("  %-12s  %-10s  %10s  %s\n",
               "------------", "----------", "----------", "----------");
        for (size_t i = 0; i < amostra; i++) {
            const RegistoAr *r = &colecao->dados[i];
            if (r->co_gt > VALOR_INVALIDO) {
                printf("  %-12s  %-10s  %10.4f  %s\n",
                       r->data, r->hora, r->co_gt,
                       estado_para_string(r->estado));
            } else {
                printf("  %-12s  %-10s  %10s  %s\n",
                       r->data, r->hora, "INVALIDO",
                       estado_para_string(r->estado));
            }
        }
    }

    pausar();
}

/* =========================================================================
 * menu_mostrar_estatisticas
 * ========================================================================= */
void menu_mostrar_estatisticas(const ColecaoRegistos *colecao,
                               EstatisticasSensor    *stats) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  OPCAO 2 -- ESTATISTICAS GERAIS\n");
    imprimir_sublinha();

    if (colecao->tamanho == 0) {
        printf("  [!] Nenhum dado carregado. Use a opcao 1 primeiro.\n");
        pausar();
        return;
    }

    TipoSensor sensor = escolher_sensor();

    printf("\n  A calcular estatisticas para %s...\n\n",
           sensor_para_string(sensor));

    if (calcular_estatisticas(colecao, sensor, stats) != 0) {
        printf("  [ERRO] Nao foi possivel calcular as estatisticas.\n");
        pausar();
        return;
    }

    imprimir_sublinha();
    printf("  RESULTADOS PARA %s\n", sensor_para_string(sensor));
    imprimir_sublinha();
    printf("  %-24s : %10.4f\n", "Media",                 stats->media);
    printf("  %-24s : %10.4f\n", "Mediana",               stats->mediana);
    printf("  %-24s : %10.4f\n", "Moda (1 casa decimal)", stats->moda);
    printf("  %-24s : %10d\n",   "Moda Inteira",          stats->moda_inteira);
    printf("  %-24s : %s\n",     "Moda Estado Poluicao",  estado_para_string(stats->moda_estado));
    printf("  %-24s : %10.4f\n", "Desvio Padrao",         stats->desvio_padrao);
    printf("  %-24s : %10.4f\n", "Minimo",                stats->minimo);
    printf("  %-24s : %10.4f\n", "Maximo",                stats->maximo);
    imprimir_sublinha();
    printf("  Registos totais     : %zu\n", colecao->tamanho);
    printf("  Registos validos    : %zu\n", stats->n_validos);
    printf("  Registos invalidos  : %zu\n", colecao->tamanho - stats->n_validos);
    imprimir_sublinha();

    /* Distribuição por estado de poluição (baseado em CO) */
    size_t contagem[4] = {0, 0, 0, 0};
    for (size_t i = 0; i < colecao->tamanho; i++) {
        int est = (int) colecao->dados[i].estado;
        if (est >= 0 && est <= 3) contagem[est]++;
    }
    printf("\n  DISTRIBUICAO POR ESTADO DE POLUICAO (CO):\n");
    printf("  %-20s : %zu registos\n", estado_para_string(ESTADO_SEGURO),   contagem[ESTADO_SEGURO]);
    printf("  %-20s : %zu registos\n", estado_para_string(ESTADO_ALERTA),   contagem[ESTADO_ALERTA]);
    printf("  %-20s : %zu registos\n", estado_para_string(ESTADO_PERIGO),   contagem[ESTADO_PERIGO]);
    printf("  %-20s : %zu registos\n", estado_para_string(ESTADO_INVALIDO), contagem[ESTADO_INVALIDO]);

    pausar();
}

/* =========================================================================
 * menu_listar_anomalias
 * ========================================================================= */
void menu_listar_anomalias(const ColecaoRegistos *colecao,
                           EstatisticasSensor    *stats) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  OPCAO 3 -- ANOMALIAS (OUTLIERS)\n");
    imprimir_sublinha();

    if (colecao->tamanho == 0) {
        printf("  [!] Nenhum dado carregado. Use a opcao 1 primeiro.\n");
        pausar();
        return;
    }

    TipoSensor sensor = escolher_sensor();

    if (calcular_estatisticas(colecao, sensor, stats) != 0) {
        printf("  [ERRO] Nao foi possivel calcular as estatisticas para %s.\n",
               sensor_para_string(sensor));
        pausar();
        return;
    }

    printf("\n  Criterio: %s fora do intervalo [media +/- 2 x desvio_padrao]\n",
           sensor_para_string(sensor));
    printf("  Media: %.4f | Desvio Padrao: %.4f\n",
           stats->media, stats->desvio_padrao);

    int n = listar_anomalias(colecao, sensor, stats);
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
void menu_exportar_relatorio(const ColecaoRegistos *colecao,
                             EstatisticasSensor    *stats) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  OPCAO 4 -- EXPORTAR RELATORIO DE ANOMALIAS\n");
    imprimir_sublinha();

    if (colecao->tamanho == 0) {
        printf("  [!] Nenhum dado carregado. Use a opcao 1 primeiro.\n");
        pausar();
        return;
    }

    TipoSensor sensor = escolher_sensor();

    if (calcular_estatisticas(colecao, sensor, stats) != 0) {
        printf("  [ERRO] Nao foi possivel calcular as estatisticas para %s.\n",
               sensor_para_string(sensor));
        pausar();
        return;
    }

    char caminho[256];
    printf("\n");
    ler_caminho_ficheiro("  Caminho do relatorio", CAMINHO_RELATORIO, caminho, sizeof(caminho));

    printf("\n  A exportar para '%s'...\n\n", caminho);

    if (exportar_relatorio(caminho, colecao, sensor, stats) == 0) {
        printf("  Relatorio exportado com sucesso!\n");
        printf("  Ficheiro guardado em: %s\n", caminho);
    } else {
        printf("  [ERRO] Nao foi possivel criar o ficheiro de relatorio.\n");
    }

    pausar();
}

/* =========================================================================
 * menu_adicionar_leitura
 * ========================================================================= */
void menu_adicionar_leitura(ColecaoRegistos *colecao) {
    limpar_ecra();
    mostrar_cabecalho();
    printf("  OPCAO 5 -- ADICIONAR NOVA LEITURA MANUAL\n");
    imprimir_sublinha();
    printf("  Preencha os campos seguintes. Para sensores, use -200 se nao\n");
    printf("  tiver o valor (medicao em falta).\n\n");

    RegistoAr r;
    memset(&r, 0, sizeof(RegistoAr));

    /* ---- Data ---- */
    char buffer[64];
    printf("  Data (DD/MM/AAAA) : ");
    ler_linha(buffer, sizeof(buffer));
    if (strlen(buffer) == 0) {
        strcpy(buffer, "00/00/0000");
    }
    strncpy(r.data, buffer, TAM_DATA - 1);
    r.data[TAM_DATA - 1] = '\0';

    /* ---- Hora ---- */
    printf("  Hora (HH.MM.SS)   : ");
    ler_linha(buffer, sizeof(buffer));
    if (strlen(buffer) == 0) {
        strcpy(buffer, "00.00.00");
    }
    strncpy(r.hora, buffer, TAM_HORA - 1);
    r.hora[TAM_HORA - 1] = '\0';

    /* ---- Sensores de referência ---- */
    r.co_gt       = ler_double("  CO(GT)  [mg/m3, -200 se invalido] : ");
    r.c6h6_gt     = ler_double("  C6H6(GT) [ug/m3]                  : ");
    r.nox_gt      = ler_double("  NOx(GT) [ppb]                     : ");
    r.no2_gt      = ler_double("  NO2(GT) [ug/m3]                   : ");

    /* ---- Sensores electroquímicos ---- */
    r.pt08_s1_co   = ler_inteiro("  PT08.S1 (CO sensor)               : ", -200, 9999);
    r.pt08_s2_nmhc = ler_inteiro("  PT08.S2 (NMHC sensor)             : ", -200, 9999);
    r.pt08_s3_nox  = ler_inteiro("  PT08.S3 (NOx sensor)              : ", -200, 9999);
    r.pt08_s4_no2  = ler_inteiro("  PT08.S4 (NO2 sensor)              : ", -200, 9999);
    r.pt08_s5_o3   = ler_inteiro("  PT08.S5 (O3 sensor)               : ", -200, 9999);

    /* ---- Variáveis ambientais ---- */
    r.nmhc_gt      = ler_inteiro("  NMHC(GT) [ug/m3, -200 se invalido]: ", -200, 9999);
    r.temperatura  = ler_double("  Temperatura [graus C]              : ");
    r.humidade_rel = ler_double("  Humidade relativa [%]              : ");
    r.humidade_abs = ler_double("  Humidade absoluta [g/m3]           : ");

    /* Adicionar à colecção */
    if (colecao_adicionar(colecao, r) == 0) {
        printf("\n  Registo adicionado com sucesso!\n");
        printf("  Estado de poluicao classificado: %s\n",
               estado_para_string(colecao->dados[colecao->tamanho - 1].estado));
        printf("  Total de registos agora: %zu\n", colecao->tamanho);
    } else {
        printf("\n  [ERRO] Nao foi possivel adicionar o registo (memoria insuficiente).\n");
    }

    pausar();
}

/* =========================================================================
 * executar_menu
 * Loop principal: repete até opção 0.
 * ========================================================================= */
void executar_menu(ColecaoRegistos *colecao) {
    EstatisticasSensor stats;
    memset(&stats, 0, sizeof(EstatisticasSensor));

    int opcao;
    do {
        opcao = mostrar_menu_principal(colecao);

        switch (opcao) {
            case 1:
                menu_carregar_dataset(colecao);
                /* Invalidar estatísticas anteriores após novo carregamento */
                memset(&stats, 0, sizeof(EstatisticasSensor));
                break;

            case 2:
                menu_mostrar_estatisticas(colecao, &stats);
                break;

            case 3:
                menu_listar_anomalias(colecao, &stats);
                break;

            case 4:
                menu_exportar_relatorio(colecao, &stats);
                break;

            case 5:
                menu_adicionar_leitura(colecao);
                /* Estatísticas invalidadas após adicionar novo registo */
                memset(&stats, 0, sizeof(EstatisticasSensor));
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
