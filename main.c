/*
 * Utilização de IA
 * Ferramenta: [nome da ferramenta]
 * Nível de Pensamento: [baixo/medio/alto]
 * Finalidade: estruturação e explicação da função main, menu interativo e ligação aos módulos
 * Partes afetadas: main.c
 * Alterações realizadas pelo estudante: [descreve aqui as tuas adaptações e verificações]
 */

#include <stdio.h>                                      // Inclui funções padrão de entrada/saída (printf, scanf, fgets, getchar)
#include <stdlib.h>                                     // Inclui utilitários gerais (gestão de memória e tipos padrão)
#include <string.h>                                     // Inclui strcspn para remover quebras de linha (\n e \r\n)
#include "dados.h"                                      // Inclui RegistoAr, ColecaoRegistos e funções da Fase 1
#include "ficheiros.h"                                  // Inclui carregar_csv e exportar_relatorio_anomalias da Fase 2
#include "estatistica.h"                                // Inclui ResumoEstatistico, estatísticas e outliers da Fase 3

// Função auxiliar (static = visível apenas neste ficheiro) para limpar carateres restantes no buffer do teclado
static void limpar_buffer_linha(void) {                 // Não recebe argumentos nem devolve valor
    int c;                                              // Guarda o caráter lido (int para detetar EOF corretamente)
    while ((c = getchar()) != '\n' && c != EOF) {       // Descarta carateres até encontrar fim de linha ou fim de entrada
    }
}

static bool tem_extensao_txt(const char *nome) {         // Verifica se o nome termina em ".txt" e tem pelo menos 1 caráter antes
    if (nome == NULL) {                                 // Garante que o ponteiro não é nulo
        return false;                                   // Rejeita ponteiro inválido
    }
    size_t len = strlen(nome);                          // Calcula o tamanho da string
    if (len <= 4) {                                     // Exige algo antes de ".txt" (".txt" sozinho tem 4 carateres)
        return false;                                   // Rejeita nomes vazios ou curtos demais
    }
    return strcmp(nome + len - 4, ".txt") == 0;         // Devolve true se os últimos 4 carateres forem exatamente ".txt"
}

int main(void) {                                        // Ponto de entrada do programa
    ColecaoRegistos colecao;                            // Estrutura que guarda o ponteiro dinâmico, total e capacidade
    if (!inicializar_colecao(&colecao, 50)) {           // Inicializa a coleção dinâmica com capacidade inicial de 50 registos
        printf("Erro critico ao inicializar memoria.\n"); // Informa caso falhe a alocação inicial
        return 1;                                       // Termina com código de erro se não houver memória inicial
    }

    ResumoEstatistico resumo;                          // Declarada uma única vez no âmbito de main para evitar redeclarações
    int opcao = -1;                                     // Guarda a opção escolhida pelo utilizador

    do { 
        printf("============================================================\n"); // Separador visual do menu                                              // Inicia o ciclo do menu interativo
        printf("ANALISE DE DADOS DE QUALIDADE DO AR (Registos: %zu / Cap: %zu)\n",
               colecao.total, colecao.capacidade);      // Mostra os contadores atuais de registos e capacidade
        printf("============================================================\n\n"); // Separador visual do menu
        printf("1. Carregar dataset do ficheiro CSV\n");                          // Opção 1: carregar CSV
        printf("2. Mostrar estatisticas gerais (Media, Mediana, Moda, Desvio Padrao)\n"); // Opção 2: estatísticas
        printf("3. Detetar e listar anomalias (Outliers)\n");                     // Opção 3: outliers
        printf("4. Exportar relatorio de anomalias para um novo ficheiro\n");     // Opção 4: exportar relatório
        printf("5. Adicionar nova leitura de dados\n");                           // Opção 5: inserir leitura manual
        printf("0. Sair\n");                                                      // Opção 0: sair e libertar memória
        printf("Escolha uma opcao: ");                                            // Solicita a escolha ao utilizador

        if (scanf("%d", &opcao) != 1) {                 // Lê um inteiro; se não for um número válido:
            printf("Entrada invalida. Introduza um numero.\n"); // Avisa o utilizador
            limpar_buffer_linha();                      // Limpa a entrada inválida do buffer
            opcao = -1;                                 // Garante valor neutro
            continue;                                   // Volta ao início do ciclo do-while
        }
        limpar_buffer_linha();                          // Limpa o '\n' deixado pelo scanf no buffer

        switch (opcao) {                                // Seleciona a ação conforme a opção escolhida
            case 1: {                                   // Bloco isolado para variáveis locais do case 1
                char caminho[256];                      // Guarda o nome ou caminho do ficheiro CSV
                printf("Nome/caminho do ficheiro CSV: "); // Pede o ficheiro ao utilizador
                if (fgets(caminho, sizeof(caminho), stdin) != NULL) { // Lê a linha com o caminho
                    caminho[strcspn(caminho, "\r\n")] = '\0'; // Remove '\n' ou '\r\n' no final
                    if (carregar_csv(caminho, &colecao)) { // Carrega os registos do CSV para a coleção dinâmica
                        printf("Dataset carregado com sucesso! Total atual: %zu registos.\n", colecao.total); // Confirma
                    } else {                            // Se falhar a abertura ou leitura:
                        printf("Falha ao carregar o ficheiro CSV.\n"); // Informa o erro
                    }
                }
                break;                                  // Sai do switch
            }

            case 2: {                                   // Bloco isolado para variáveis locais do case 2
                if (colecao.total == 0) {             // Verifica se existem registos carregados
                    printf("Sem registos carregados para calcular estatisticas.\n"); // Avisa se vazio
                    break;                              // Sai do switch
                }

                size_t n = colecao.total;             // Número de registos disponíveis
                double *arr_co = malloc(n * sizeof(double));   // Array temporário para valores de CO
                double *arr_temp = malloc(n * sizeof(double)); // Array temporário para valores de Temperatura
                double *arr_nox = malloc(n * sizeof(double));  // Array temporário para valores de NOx

                if (arr_co == NULL || arr_temp == NULL || arr_nox == NULL) { // Garante que todas as alocações resultaram
                    free(arr_co);                       // Liberta o que eventualmente foi alocado
                    free(arr_temp);                     // Liberta o que eventualmente foi alocado
                    free(arr_nox);                      // Liberta o que eventualmente foi alocado
                    printf("Erro de memoria ao preparar estatisticas.\n"); // Informa o erro
                    break;                              // Sai do switch
                }

                for (size_t i = 0; i < n; i++) {        // Preenche os três arrays com os dados da coleção
                    arr_co[i] = colecao.itens[i].co;    // Copia leitura de CO
                    arr_temp[i] = colecao.itens[i].temperatura; // Copia leitura de Temperatura
                    arr_nox[i] = colecao.itens[i].nox;  // Copia leitura de NOx
                }

                EstatisticasVariavel est_co, est_temp, est_nox; // Estruturas com os resultados de cada variável
                bool ok_co = calcular_estatisticas_array(arr_co, n, &est_co);     // Estatísticas de CO
                bool ok_temp = calcular_estatisticas_array(arr_temp, n, &est_temp); // Estatísticas de Temperatura
                bool ok_nox = calcular_estatisticas_array(arr_nox, n, &est_nox);  // Estatísticas de NOx

                free(arr_co);                           // Liberta array auxiliar de CO
                free(arr_temp);                         // Liberta array auxiliar de Temperatura
                free(arr_nox);                          // Liberta array auxiliar de NOx

                if (!ok_co || !ok_temp || !ok_nox) {    // Verifica se algum cálculo falhou
                    printf("Erro ao calcular estatisticas gerais.\n"); // Mensagem de erro
                    break;                              // Sai do switch
                }

                printf("\n--- ESTATISTICAS GERAIS (CO) ---\n"); // Cabeçalho CO
                printf("Media:         %.2f\n", est_co.media);         // Média do CO
                printf("Desvio Padrao: %.2f\n", est_co.desvio_padrao); // Desvio padrão do CO
                printf("Mediana:       %.2f\n", est_co.mediana);       // Mediana do CO
                printf("Minimo:        %.2f\n", est_co.minimo);        // Mínimo do CO
                printf("Maximo:        %.2f\n", est_co.maximo);        // Máximo do CO

                printf("\n--- ESTATISTICAS GERAIS (TEMPERATURA) ---\n"); // Cabeçalho Temperatura
                printf("Media:         %.2f\n", est_temp.media);         // Média da Temperatura
                printf("Desvio Padrao: %.2f\n", est_temp.desvio_padrao); // Desvio padrão da Temperatura
                printf("Mediana:       %.2f\n", est_temp.mediana);       // Mediana da Temperatura
                printf("Minimo:        %.2f\n", est_temp.minimo);        // Mínimo da Temperatura
                printf("Maximo:        %.2f\n", est_temp.maximo);        // Máximo da Temperatura

                printf("\n--- ESTATISTICAS GERAIS (NOX) ---\n"); // Cabeçalho NOx
                printf("Media:         %.2f\n", est_nox.media);         // Média do NOx
                printf("Desvio Padrao: %.2f\n", est_nox.desvio_padrao); // Desvio padrão do NOx
                printf("Mediana:       %.2f\n", est_nox.mediana);       // Mediana do NOx
                printf("Minimo:        %.2f\n", est_nox.minimo);        // Mínimo do NOx
                printf("Maximo:        %.2f\n", est_nox.maximo);        // Máximo do NOx

                // Se já tinhas impressão da Moda (Estado) no case 2, mantém aqui logo a seguir
                break;                                  // Sai do switch
            }

            case 3: {                                   // Bloco isolado para o case 3
                if (calcular_estatisticas_co(&colecao, &resumo)) { // Calcula média e desvio padrão atuais
                    printf("\n--- ANOMALIAS DETETADAS (OUTLIERS) ---\n"); // Cabeçalho da listagem
                    size_t total_out = contar_e_listar_outliers_co(&colecao, resumo.media, resumo.desvio_padrao, true); // Lista e conta
                    printf("Total de anomalias encontradas: %zu\n", total_out); // Mostra o total
                } else {                                // Se não existirem dados:
                    printf("Sem registos carregados para analisar anomalias.\n"); // Avisa o utilizador
                }
                break;                                  // Sai do switch
            }

            case 4: {                                   // Bloco isolado para o case 4
               if (!calcular_estatisticas_co(&colecao, &resumo)) { // Garante que há dados e obtém média e DP
                    printf("Sem registos carregados para exportar.\n"); // Avisa se estiver vazio
                    break;                              // Sai do switch
                }

                char saida[256];                        // Guarda o nome do ficheiro de relatório a criar
                bool nome_valido = false;               // Indica se o nome termina em ".txt" com texto antes

                do {                                    // Repete enquanto o nome não tiver a extensão ".txt"
                    printf("Nome do ficheiro de relatorio a criar (ex: relatorio.txt): "); // Pede o nome do ficheiro
                    if (fgets(saida, sizeof(saida), stdin) == NULL) { // Lê o nome do ficheiro
                        break;                          // Sai se falhar a leitura
                    }
                    saida[strcspn(saida, "\r\n")] = '\0'; // Remove '\n' ou '\r\n' no final

                    if (tem_extensao_txt(saida)) {      // Verifica se tem pelo menos 1 caráter antes de ".txt" e termina em ".txt"
                        nome_valido = true;             // Marca como válido para sair do ciclo
                    } else {                            // Se não terminar em ".txt":
                        printf("Insira corretamente (nomeficheiro.txt)\n"); // Mostra a mensagem pedida
                    }
                } while (!nome_valido);                 // Continua a pedir enquanto não for válido

                if (!nome_valido) {                     // Se saiu do ciclo por erro de leitura (EOF):
                    break;                              // Sai do switch sem tentar exportar
                }

                double lim_inf = resumo.media - (2.0 * resumo.desvio_padrao); // Calcula limite inferior (média - 2*DP)
                double lim_sup = resumo.media + (2.0 * resumo.desvio_padrao); // Calcula limite superior (média + 2*DP)
                if (exportar_relatorio_anomalias(saida, &colecao, lim_inf, lim_sup)) { // Escreve o ficheiro
                    printf("Relatorio exportado com sucesso para '%s'.\n", saida); // Confirma exportação
                } else {                                // Se falhar a escrita:
                    printf("Erro ao exportar relatorio.\n"); // Informa o erro
                }
                break;                                  // Sai do switch
            }

            case 5: {                                   // Bloco isolado para o case 5
                RegistoAr novo;                         // Estrutura temporária para a nova leitura
                printf("Data e Hora (ex: 10/03/2004 18.00.00): "); // Pede data e hora
                if (fgets(novo.data_hora, sizeof(novo.data_hora), stdin) == NULL) { // Lê a string
                    break;                              // Sai se falhar a leitura
                }
                novo.data_hora[strcspn(novo.data_hora, "\r\n")] = '\0'; // Remove '\n' no final

                printf("Valor de CO: ");                // Pede o valor de CO
                if (scanf("%lf", &novo.co) != 1) {      // Lê double de CO
                    printf("Valor invalido.\n");        // Avisa se não for número
                    limpar_buffer_linha();              // Limpa buffer
                    break;                              // Sai do switch
                }

                printf("Temperatura: ");                // Pede a temperatura
                if (scanf("%lf", &novo.temperatura) != 1) { // Lê double de temperatura
                    printf("Valor invalido.\n");        // Avisa se não for número
                    limpar_buffer_linha();              // Limpa buffer
                    break;                              // Sai do switch
                }

                printf("Valor de NOx: ");               // Pede o valor de NOx
                if (scanf("%lf", &novo.nox) != 1) {     // Lê double de NOx
                    printf("Valor invalido.\n");        // Avisa se não for número
                    limpar_buffer_linha();              // Limpa buffer
                    break;                              // Sai do switch
                }
                limpar_buffer_linha();                  // Limpa o '\n' pendente após o último scanf

                novo.estado = classificar_co(novo.co);  // Classifica o estado de poluição pelo CO
                if (adicionar_registo(&colecao, novo)) { // Adiciona à coleção (com realloc automático se cheio)
                    printf("Registo adicionado! (Registos: %zu / Cap: %zu)\n", colecao.total, colecao.capacidade); // Confirma
                } else {                                // Se o realloc falhar:
                    printf("Erro de memoria ao adicionar registo.\n"); // Informa falha de memória
                }
                break;                                  // Sai do switch
            }

            case 0:                                     // Opção 0: sair do programa
                libertar_colecao(&colecao);             // Liberta toda a memória dinâmica alocada (free)
                printf("A sair e a libertar memoria...\n"); // Informa o utilizador
                break;                                  // Sai do switch

            default:                                    // Qualquer outro número não listado
                printf("Opcao indisponivel.\n");        // Informa que a opção não existe
                break;                                  // Sai do switch
        }
    } while (opcao != 0);                               // Repete o menu até o utilizador escolher 0

    return 0;                                           // Termina a função main com sucesso
}