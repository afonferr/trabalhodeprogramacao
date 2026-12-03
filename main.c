/*
 * Utilização de IA
 * Ferramenta: [nome da ferramenta]
 * Nível de Pensamento: [baixo/medio/alto]
 * Finalidade: explicação linha a linha da estrutura do menu em main.c
 * Partes afetadas: main.c (função main e ciclo do menu)
 * Alterações realizadas pelo estudante: [descreve aqui as tuas adaptações e nomes de funções]
 */

#include <stdio.h>        // Inclui funções padrão de entrada/saída (ex: printf, scanf, getchar)
#include <stdlib.h>       // Inclui utilitários gerais (ex: gestão de memória e constantes como EXIT_SUCCESS)
#include "dados.h"        // Inclui as estruturas (RegistoAr, ColecaoRegistos) e gestão do array dinâmico
#include "ficheiros.h"    // Inclui as funções de leitura do CSV e exportação de relatórios
#include "estatistica.h"  // Inclui os cálculos estatísticos (média, mediana, moda, desvio padrão, outliers)

// Função auxiliar (static = visível apenas neste ficheiro) para limpar o lixo do teclado
static void limpar_buffer_linha(void) {
    int c;                                                // Guarda cada caráter lido (int para suportar EOF)
    while ((c = getchar()) != '\n' && c != EOF) { 
        // Lê e descarta carateres até encontrar ENTER ('\n') ou fim de ficheiro
    }
}

int main(void) {
    ColecaoRegistos colecao;                              // Declara a estrutura que guarda o ponteiro dinâmico, total e capacidade
    inicializar_colecao(&colecao, 50);                    // Aloca memória inicial para 50 registos (passa endereço & para alterar a struct)

    int opcao = -1;                                       // Guarda a escolha do utilizador; inicia a -1 para não coincidir com nenhuma opção válida

    do {                                                  // Inicia o ciclo do menu (executa pelo menos uma vez antes de verificar a condição)
        // Mostra o cabeçalho exigido no enunciado com os contadores atualizados (%zu é o especificador para size_t)
        printf("\nANALISE DE DADOS DE QUALIDADE DO AR (Registos: %zu / Cap: %zu)\n",
               colecao.total, colecao.capacidade);
        printf("============================================================\n"); // Linha visual separadora
        printf("1. Carregar dataset do ficheiro CSV\n");                            // Opção para importar dados do ficheiro
        printf("2. Mostrar estatisticas gerais (Media, Mediana, Moda, Desvio Padrao)\n"); // Opção para calcular e mostrar métricas
        printf("3. Detetar e listar anomalias (Outliers)\n");                       // Opção para identificar valores fora do normal
        printf("4. Exportar relatorio de anomalias para um novo ficheiro\n");       // Opção para gravar resultados num ficheiro
        printf("5. Adicionar nova leitura de dados\n");                             // Opção para inserir um registo manualmente
        printf("0. Sair\n");                                                        // Opção para terminar o programa
        printf("Escolha uma opcao: ");                                              // Pede ao utilizador que escreva o número da opção

        // Lê um inteiro do teclado; scanf devolve 1 se leu com sucesso um número
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida. Introduza um numero.\n"); // Avisa o utilizador caso tenha escrito letras ou símbolos
            limpar_buffer_linha();                        // Limpa os carateres inválidos que ficaram presos no buffer do teclado
            opcao = -1;                                   // Garante que a opção não fica com um valor residual inválido
            continue;                                     // Salta o resto desta iteração e volta ao topo do ciclo do-while
        }
        limpar_buffer_linha();                            // Limpa o '\n' (ENTER) que ficou no buffer após ler o número

        switch (opcao) {                                  // Decide qual bloco executar consoante o número guardado em 'opcao'
            case 1:                                       // Se o utilizador escolheu 1:
                /* Chamar funcao de carregamento do CSV */
                break;                                    // Sai do switch (evita executar os casos seguintes)
            case 2:                                       // Se o utilizador escolheu 2:
                /* Verificar colecao.total > 0 e chamar funcoes de estatistica */
                break;                                    // Sai do switch
            case 3:                                       // Se o utilizador escolheu 3:
                /* Verificar colecao.total > 0 e chamar funcao de outliers */
                break;                                    // Sai do switch
            case 4:                                       // Se o utilizador escolheu 4:
                /* Chamar funcao de exportacao para ficheiro */
                break;                                    // Sai do switch
            case 5:                                       // Se o utilizador escolheu 5:
                /* Ler campos da nova leitura e adicionar a &colecao */
                break;                                    // Sai do switch
            case 0:                                       // Se o utilizador escolheu 0:
                libertar_colecao(&colecao);               // Liberta a memória dinâmica (free) antes de encerrar para evitar memory leaks
                printf("A sair e a libertar memoria...\n"); // Informa o utilizador que o programa vai terminar
                break;                                    // Sai do switch
            default:                                      // Se o número não for nenhum dos anteriores (ex: 9 ou -2):
                printf("Opcao indisponivel.\n");          // Informa que a opção não existe
                break;                                    // Sai do switch
        }
    } while (opcao != 0);                                 // Repete o menu enquanto o utilizador não escolher 0 (Sair)

    return 0;                                             // Termina a função main indicando ao sistema operativo que correu sem erros
}