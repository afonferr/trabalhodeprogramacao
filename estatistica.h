/*
 * Utilização de IA
 * Ferramenta: [nome da ferramenta]
 * Nível de Pensamento: [baixo/medio/alto]
 * Finalidade: estruturação e explicação das métricas estatísticas e deteção de outliers em C
 * Partes afetadas: estatistica.h
 * Alterações realizadas pelo estudante: [descreve aqui as tuas adaptações de nomes e parâmetros]
 */

#ifndef ESTATISTICA_H                                   // Inicia a guarda de inclusão para evitar inclusões duplicadas
#define ESTATISTICA_H                                   // Define ESTATISTICA_H na primeira inclusão

#include <stddef.h>                                     // Inclui size_t para dimensões e contagens
#include <stdbool.h>                                    // Inclui bool, true e false
#include "dados.h"                                      // Inclui RegistoAr, ColecaoRegistos e EstadoQualidade

typedef struct {                                        // Agrupa todas as métricas estatísticas calculadas para um sensor
    double media;                                       // Média aritmética dos valores
    double desvio_padrao;                               // Desvio padrão amostral ou populacional (conforme critério do grupo)
    double mediana;                                     // Valor central após ordenação num array auxiliar
    double minimo;                                      // Menor valor encontrado
    double maximo;                                      // Maior valor encontrado
    EstadoQualidade moda_estado;                        // Estado de qualidade do ar (enum) que mais se repete
    size_t contagem_estados[3];                         // Contagem de registos por estado (SEGURO, ALERTA, PERIGO)
} ResumoEstatistico;                                    // Nome da estrutura com os resultados estatísticos

bool calcular_estatisticas_co(const ColecaoRegistos *colecao, ResumoEstatistico *resumo); // Calcula métricas de CO via ponteiro constante para leitura
size_t contar_e_listar_outliers_co(const ColecaoRegistos *colecao, double media, double desvio_padrao, bool imprimir); // Deteta/imprime valores fora de [media - 2*dp, media + 2*dp]

#endif                                                  // Termina a guarda de inclusão