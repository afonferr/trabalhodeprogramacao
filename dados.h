/*
 * Utilização de IA
 * Ferramenta: [nome da ferramenta]
 * Nível de Pensamento: [baixo/medio/alto]
 * Finalidade: estruturação e explicação da modelação de dados e gestão de memória em C
 * Partes afetadas: dados.h
 * Alterações realizadas pelo estudante: [descreve aqui as tuas adaptações de campos, nomes e limiares]
 */

#ifndef DADOS_H                                         // Inicia guarda de inclusão: evita incluir este ficheiro duas vezes
#define DADOS_H                                         // Define o símbolo DADOS_H na primeira inclusão

#include <stddef.h>                                     // Inclui o tipo size_t (usado para tamanhos e capacidades)
#include <stdbool.h>                                    // Inclui o tipo bool e constantes true / false

typedef enum {                                          // Define um tipo enumerado para classificar o nível de poluição
    ESTADO_SEGURO = 0,                                  // Representa valores de poluente dentro do intervalo seguro
    ESTADO_ALERTA = 1,                                  // Representa valores de poluente em nível de atenção/alerta
    ESTADO_PERIGO = 2                                   // Representa valores de poluente críticos ou perigosos
} EstadoQualidade;                                      // Nome do tipo enumerado criado com typedef

typedef struct {                                        // Define a estrutura que representa uma leitura do sensor
    char data_hora[25];                                 // Guarda data e hora (ex: "10/03/2004 18:00:00"); +1 para '\0'
    double temperatura;                                 // Guarda a leitura de temperatura em vírgula flutuante dupla precisão
    double co;                                          // Guarda a concentração de Monóxido de Carbono (CO)
    double nox;                                         // Guarda a concentração de Óxidos de Azoto (NOx)
    EstadoQualidade estado;                             // Guarda a classificação de qualidade do ar calculada para o registo
} RegistoAr;                                            // Nome da estrutura para cada linha/registo de dados

typedef struct {                                        // Define a estrutura que gere o array dinâmico de registos
    RegistoAr *itens;                                   // Ponteiro para o bloco de memória dinâmico com os RegistoAr
    size_t total;                                       // Quantidade atual de registos válidos guardados no array
    size_t capacidade;                                  // Capacidade máxima atual alocada na memória dinâmica
} ColecaoRegistos;                                      // Nome da estrutura de controlo da coleção dinâmica

bool inicializar_colecao(ColecaoRegistos *c, size_t cap_inicial); // Aloca memória inicial para 'cap_inicial' registos
bool adicionar_registo(ColecaoRegistos *c, RegistoAr novo);       // Insere um registo, duplicando a capacidade via realloc se cheio
void libertar_colecao(ColecaoRegistos *c);                          // Liberta a memória dinâmica com free e repõe os campos a zero/NULL
EstadoQualidade classificar_co(double co);                          // Classifica o nível de CO em seguro, alerta ou perigo

#endif                                                  // Fecha a guarda de inclusão #ifndef DADOS_H