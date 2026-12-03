/*
 * Utilização de IA
 * Ferramenta: [nome da ferramenta]
 * Nível de Pensamento: [baixo/medio/alto]
 * Finalidade: estruturação e explicação da leitura de CSV e escrita de relatórios em C
 * Partes afetadas: ficheiros.h
 * Alterações realizadas pelo estudante: [descreve aqui as tuas adaptações de assinaturas e nomes]
 */

#ifndef FICHEIROS_H                                     // Inicia a guarda de inclusão para evitar incluir este ficheiro duas vezes
#define FICHEIROS_H                                     // Define FICHEIROS_H na primeira inclusão

#include <stdbool.h>                                    // Inclui bool, true e false
#include <stddef.h>                                     // Inclui size_t
#include "dados.h"                                      // Inclui RegistoAr e ColecaoRegistos

bool carregar_csv(const char *caminho_ficheiro, ColecaoRegistos *colecao); // Lê um ficheiro CSV e insere registos na coleção dinâmica
bool exportar_relatorio_anomalias(const char *caminho_saida, const ColecaoRegistos *colecao, double limite_inferior, double limite_superior); // Escreve relatório de anomalias num ficheiro de texto

#endif                                                  // Termina a guarda de inclusão