/*
 * Utilização de IA
 * Ferramenta: [nome da ferramenta]
 * Nível de Pensamento: [baixo/medio/alto]
 * Finalidade: explicação linha a linha de média, desvio padrão, mediana (Bubble Sort em array auxiliar), moda e outliers
 * Partes afetadas: estatistica.c
 * Alterações realizadas pelo estudante: [descreve aqui as tuas adaptações, filtros de valores inválidos e fórmula de DP]
 */

#include <stdio.h>                                      // Inclui printf para listagem de anomalias
#include <stdlib.h>                                     // Inclui malloc e free para o array auxiliar de ordenação
#include <math.h>                                       // Inclui sqrt() para o cálculo do desvio padrão
#include "estatistica.h"                                  // Inclui as declarações deste módulo

// Função auxiliar baseada no Bubble Sort para ordenar um array auxiliar de doubles sem alterar o array original
static void ordenar_valores(double valores[], size_t n) { // Recebe o array auxiliar e o número de elementos 'n'
    if (valores == NULL || n < 2) {                     // Se não houver elementos ou só houver 1, já está ordenado
        return;                                         // Sai sem fazer trocas
    }

    for (size_t i = 0; i < n - 1; i++) {                  // Passagens exteriores do Bubble Sort
        for (size_t j = 0; j < n - i - 1; j++) {        // Compara pares adjacentes até à parte já ordenada no fim
            if (valores[j] > valores[j + 1]) {          // Se o elemento atual for maior que o seguinte:
                double temporario = valores[j];         // Guarda temporariamente o valor atual
                valores[j] = valores[j + 1];            // Move o valor menor para a posição anterior
                valores[j + 1] = temporario;            // Coloca o valor maior na posição seguinte
            }
        }
    }
}

// Calcula a mediana a partir de um array auxiliar já ordenado do menor para o maior
static double calcular_mediana_ordenada(const double ordenados[], size_t n) { // Recebe array ordenado (só leitura) e tamanho 'n'
    if (ordenados == NULL || n == 0) {                  // Protege contra array vazio ou ponteiro nulo
        return 0.0;                                     // Devolve 0.0 se não existirem valores
    }

    if (n % 2 == 1) {                                   // Se a quantidade de elementos for ímpar:
        return ordenados[n / 2];                        // Devolve exatamente o elemento central
    } else {                                            // Se a quantidade de elementos for par:
        return (ordenados[(n / 2) - 1] + ordenados[n / 2]) / 2.0; // Devolve a média dos dois elementos centrais
    }
}

bool calcular_estatisticas_co(const ColecaoRegistos *colecao, ResumoEstatistico *resumo) { // Calcula estatísticas gerais de CO
    if (colecao == NULL || colecao->itens == NULL || colecao->total == 0 || resumo == NULL) { // Valida ponteiros e existência de dados
        return false;                                   // Devolve false se não houver registos para analisar
    }

    const RegistoAr *dados = colecao->itens;            // Ponteiro constante para leitura segura dos registos originais
    size_t n = colecao->total;                          // Número total de registos na coleção

    double soma = 0.0;                                  // Acumulador para somar todos os valores de CO
    double min_val = dados[0].co;                       // Inicializa o mínimo com o primeiro registo
    double max_val = dados[0].co;                       // Inicializa o máximo com o primeiro registo

    resumo->contagem_estados[0] = 0;                    // Zera contador de ESTADO_SEGURO
    resumo->contagem_estados[1] = 0;                    // Zera contador de ESTADO_ALERTA
    resumo->contagem_estados[2] = 0;                    // Zera contador de ESTADO_PERIGO

    for (size_t i = 0; i < n; i++) {                    // Percorre todos os registos para soma, mínimo, máximo e moda de estado
        double atual = dados[i].co;                     // Lê o valor de CO do registo atual
        soma += atual;                                  // Acumula no total para calcular a média

        if (atual < min_val) {                          // Verifica se encontrou um novo valor mínimo
            min_val = atual;                            // Atualiza o mínimo
        }
        if (atual > max_val) {                          // Verifica se encontrou um novo valor máximo
            max_val = atual;                            // Atualiza o máximo
        }

        EstadoQualidade est = dados[i].estado;          // Obtém o estado de qualidade do ar do registo atual
        if (est >= ESTADO_SEGURO && est <= ESTADO_PERIGO) { // Garante que o índice está dentro do enum válido
            resumo->contagem_estados[est]++;            // Incrementa a frequência desse estado (para a moda)
        }
    }

    double media = soma / (double)n;                    // Calcula a média aritmética convertendo 'n' para double

    double soma_quadrados = 0.0;                        // Acumulador para a soma dos desvios quadráticos em relação à média
    for (size_t i = 0; i < n; i++) {                    // Segundo ciclo para calcular a dispersão em torno da média
        double diff = dados[i].co - media;              // Calcula a diferença entre o valor observado e a média
        soma_quadrados += diff * diff;                  // Soma o quadrado da diferença (equivale a pow(diff, 2))
    }

    // Usa (n > 1 ? (n - 1) : 1) para desvio padrão amostral; se o grupo preferir populacional, use 'n'
    double variancia = soma_quadrados / (double)(n > 1 ? (n - 1) : 1); // Calcula a variância
    double desvio_padrao = sqrt(variancia);            // Calcula a raiz quadrada da variância usando <math.h>

    double *aux = malloc(n * sizeof(double));           // Aloca array auxiliar para não baralhar a ordem cronológica da coleção original
    if (aux == NULL) {                                  // Verifica se a alocação do array auxiliar falhou
        return false;                                   // Devolve false em caso de falta de memória
    }

    for (size_t i = 0; i < n; i++) {                    // Copia apenas os valores de CO para o array auxiliar
        aux[i] = dados[i].co;                           // Copia o elemento 'i'
    }

    ordenar_valores(aux, n);                            // Ordena o array auxiliar do menor para o maior
    double mediana = calcular_mediana_ordenada(aux, n); // Obtém a mediana a partir do array ordenado
    free(aux);                                          // Liberta o array auxiliar assim que deixa de ser necessário

    EstadoQualidade moda = ESTADO_SEGURO;               // Assume inicialmente ESTADO_SEGURO como moda
    size_t maior_freq = resumo->contagem_estados[0];    // Guarda a frequência inicial para comparação
    for (int e = 1; e <= 2; e++) {                      // Percorre os restantes estados do enum
        if (resumo->contagem_estados[e] > maior_freq) { // Se outro estado tiver mais ocorrências:
            maior_freq = resumo->contagem_estados[e];   // Atualiza a maior frequência
            moda = (EstadoQualidade)e;                  // Atualiza o estado que mais se repete (moda)
        }
    }

    resumo->media = media;                              // Guarda a média calculada na estrutura de resumo
    resumo->desvio_padrao = desvio_padrao;              // Guarda o desvio padrão na estrutura de resumo
    resumo->mediana = mediana;                          // Guarda a mediana na estrutura de resumo
    resumo->minimo = min_val;                           // Guarda o valor mínimo na estrutura de resumo
    resumo->maximo = max_val;                           // Guarda o valor máximo na estrutura de resumo
    resumo->moda_estado = moda;                         // Guarda a moda do estado na estrutura de resumo

    return true;                                        // Devolve true indicando que todas as métricas foram calculadas
}

size_t contar_e_listar_outliers_co(const ColecaoRegistos *colecao, double media, double desvio_padrao, bool imprimir) { // Deteta anomalias fora de 2 desvios padrão
    if (colecao == NULL || colecao->itens == NULL || colecao->total == 0) { // Valida ponteiros e existência de dados
        return 0;                                       // Devolve 0 anomalias se não houver registos
    }

    double limite_superior = media + (2.0 * desvio_padrao); // Calcula o limite superior normal (média + 2*DP)
    double limite_inferior = media - (2.0 * desvio_padrao); // Calcula o limite inferior normal (média - 2*DP)
    size_t outliers = 0;                                // Contador de registos anómalos encontrados

    for (size_t i = 0; i < colecao->total; i++) {       // Percorre os registos sem alterar os dados originais
        const RegistoAr *r = &colecao->itens[i];       // Aponta para o registo atual apenas para leitura
        if (r->co > limite_superior || r->co < limite_inferior) { // Verifica se está fora do intervalo de 2 desvios padrão
            outliers++;                                 // Incrementa o número de anomalias detetadas
            if (imprimir) {                             // Só imprime no ecrã se o parâmetro 'imprimir' for verdadeiro
                printf("Anomalia detetada na data %s: CO = %.2f (Temp = %.2f, NOx = %.2f)\n", // Mostra detalhes do registo anómalo
                       r->data_hora, r->co, r->temperatura, r->nox); // Passa os campos do registo
            }
        }
    }

    return outliers;                                    // Devolve o total de anomalias encontradas
}

// Ordena um array auxiliar de double com Bubble Sort (para calcular a mediana sem alterar o original)
static void ordenar_bubble_sort(double *arr, size_t n) { // Recebe o array auxiliar e o número de elementos
    if (arr == NULL || n < 2) {                         // Nada para ordenar se tiver 0 ou 1 elemento
        return;                                         // Termina a função
    }
    for (size_t i = 0; i < n - 1; i++) {                // Passagens pelo array
        bool trocou = false;                            // Otimização: deteta se já está ordenado
        for (size_t j = 0; j < n - 1 - i; j++) {        // Compara pares adjacentes
            if (arr[j] > arr[j + 1]) {                  // Se estiverem por ordem inversa:
                double temp = arr[j];                   // Guarda temporariamente o maior
                arr[j] = arr[j + 1];                    // Move o menor para a esquerda
                arr[j + 1] = temp;                      // Move o maior para a direita
                trocou = true;                          // Regista que houve troca
            }
        }
        if (!trocou) {                                  // Se não houve trocas, o array já está ordenado
            break;                                      // Sai mais cedo do ciclo externo
        }
    }
}

bool calcular_estatisticas_array(const double *valores, size_t n, EstatisticasVariavel *out) {
    if (valores == NULL || out == NULL || n == 0) {     // Valida ponteiros e garante que há dados
        return false;                                   // Falha se não houver registos válidos
    }

    double soma = 0.0;                                  // Acumulador para a média
    double min_val = valores[0];                        // Inicializa mínimo com o 1.º elemento
    double max_val = valores[0];                        // Inicializa máximo com o 1.º elemento

    for (size_t i = 0; i < n; i++) {                    // Percorre todos os valores
        double v = valores[i];                          // Valor atual
        soma += v;                                      // Soma para a média
        if (v < min_val) {                              // Atualiza mínimo se encontrar valor menor
            min_val = v;                                // Novo mínimo
        }
        if (v > max_val) {                              // Atualiza máximo se encontrar valor maior
            max_val = v;                                // Novo máximo
        }
    }

    double media = soma / (double)n;                    // Calcula a média aritmética

    double soma_quadrados = 0.0;                        // Acumulador para variância/desvio padrão
    for (size_t i = 0; i < n; i++) {                    // Percorre novamente os valores
        double diff = valores[i] - media;               // Desvio em relação à média
        soma_quadrados += diff * diff;                  // Soma o quadrado do desvio
    }

    // Usa n - 1 quando há mais de 1 registo (desvio padrão amostral), ou 0.0 se n == 1
    double desvio = (n > 1) ? sqrt(soma_quadrados / (double)(n - 1)) : 0.0;

    // Aloca array auxiliar para calcular a mediana sem mexer nos dados originais
    double *ordenado = malloc(n * sizeof(double));      // Reserva memória para n doubles
    if (ordenado == NULL) {                             // Verifica se o malloc falhou
        return false;                                   // Aborta em caso de falta de memória
    }

    for (size_t i = 0; i < n; i++) {                    // Copia os valores para o array auxiliar
        ordenado[i] = valores[i];                       // Cópia elemento a elemento
    }

    ordenar_bubble_sort(ordenado, n);                   // Ordena o array auxiliar

    double mediana;                                     // Guarda a mediana calculada
    if (n % 2 == 1) {                                   // Se o número de elementos for ímpar:
        mediana = ordenado[n / 2];                      // Elemento central exato
    } else {                                            // Se for par:
        mediana = (ordenado[(n / 2) - 1] + ordenado[n / 2]) / 2.0; // Média dos dois centrais
    }

    free(ordenado);                                     // Liberta a memória auxiliar sempre

    out->media = media;                                 // Preenche média
    out->desvio_padrao = desvio;                        // Preenche desvio padrão
    out->mediana = mediana;                             // Preenche mediana
    out->minimo = min_val;                              // Preenche mínimo
    out->maximo = max_val;                              // Preenche máximo
    return true;                                        // Cálculo concluído com sucesso
}