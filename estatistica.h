/*
 * Utilização de IA
 * Ferramenta: [nome da ferramenta]
 * Nível de Pensamento: [baixo/medio/alto]
 * Finalidade: estruturação e explicação das métricas estatísticas e deteção de outliers em C
 * Partes afetadas: estatistica.h
 * Alterações realizadas pelo estudante: [descreve aqui as tuas adaptações de nomes e parâmetros]
 */

#ifndef ESTATISTICA_H                                 // Inicia a guarda de inclusão para evitar inclusões repetidas
#define ESTATISTICA_H                                 // Define ESTATISTICA_H na primeira inclusão

#include <stddef.h>                                   // Inclui size_t para dimensões e contagens
#include <stdbool.h>                                  // Inclui bool, true e false
#include "dados.h"                                    // Inclui RegistoAr, ColecaoRegistros e EstadoQualidade

typedef struct {                                      // Agrupa todas as métricas estatísticas calculadas para o CO
    double media;                                     // Média aritmética dos valores
    double desvio_padrao;                             // Desvio padrão amostral ou populacional
    double mediana;                                   // Valor central após ordenação num array auxiliar
    double minimo;                                    // Menor valor encontrado
    double maximo;                                    // Maior valor encontrado
    EstadoQualidade moda_estado;                      // Estado de qualidade do ar (enum) que mais se repete
    size_t contagem_estados[3];                       // Contagem de registos por estado (SEGURO, ALERTA, PERIGO)
} ResumoEstatistico;                                  // Nome da estrutura com os resultados estatísticos do CO

typedef struct {                                      // Agrupa métricas estatísticas genéricas de uma variável
    double media;                                     // Média aritmética dos valores
    double desvio_padrao;                             // Desvio padrão dos valores
    double mediana;                                   // Valor central após ordenação
    double minimo;                                    // Menor valor encontrado
    double maximo;                                    // Maior valor encontrado
} EstatisticasVariavel;                               // Usada para CO, Temperatura e NOx na opção 2

bool calcular_estatisticas_co(const ColecaoRegistos *colecao, ResumoEstatistico *resumo); // Calcula métricas do CO
size_t contar_e_listar_outliers_co(const ColecaoRegistos *colecao, double media, double desvio_padrao, bool imprimir); // Deteta anomalias no CO
bool calcular_estatisticas_array(const double *valores, size_t n, EstatisticasVariavel *out); // Calcula métricas para qualquer array double

#endif                                                // Termina a guarda de inclusão