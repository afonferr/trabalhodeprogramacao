/*
 * Utilização de IA
 * Ferramenta: [nome da ferramenta]
 * Nível de Pensamento: [baixo/medio/alto]
 * Finalidade: explicação linha a linha de fopen, fgets, tratamento de erros e escrita de ficheiros em C
 * Partes afetadas: ficheiros.c
 * Alterações realizadas pelo estudante: [descreve aqui o parsing exato das colunas do vosso CSV e regras de escrita]
 */

#include <stdio.h>                                      // Inclui FILE, fopen, fclose, fgets, fprintf e perror
#include <string.h>                                     // Inclui strcspn, strtok, strncpy e strchr
#include <stdlib.h>                                     // Inclui strtod para converter texto em double de forma segura
#include "ficheiros.h"                                  // Inclui as declarações deste módulo

// Função auxiliar para trocar vírgula decimal por ponto decimal (ex: "2,5" -> "2.5") antes de strtod
static void normalizar_decimal(char *texto) {           // Recebe uma string editável com um número decimal
    if (texto == NULL) {                                // Garante que o ponteiro não é nulo
        return;                                         // Sai em segurança se for NULL
    }
    char *virgula = strchr(texto, ',');                 // Procura a primeira ocorrência de ',' na string
    if (virgula != NULL) {                              // Se existir uma vírgula decimal:
        *virgula = '.';                                 // Substitui ',' por '.' para compatibilidade com strtod
    }
}

// Função auxiliar para converter uma coluna de texto em double (devolve true se conversão válida)
static bool converter_double(const char *campo, double *saida) { // Recebe o texto do campo e o ponteiro para guardar o double
    if (campo == NULL || saida == NULL || *campo == '\0') { // Verifica ponteiros nulos ou campo vazio
        return false;                                   // Devolve false se não houver texto válido
    }
    char copia[64];                                     // Buffer local para não alterar a linha original durante normalização
    strncpy(copia, campo, sizeof(copia) - 1);           // Copia o campo reservando espaço para o terminador '\0'
    copia[sizeof(copia) - 1] = '\0';                    // Garante explicitamente que 'copia' termina em '\0'
    normalizar_decimal(copia);                          // Converte ',' em '.' caso o CSV use vírgula decimal

    char *fim = NULL;                                   // Ponteiro auxiliar para verificar até onde strtod conseguiu ler
    double valor = strtod(copia, &fim);                 // Converte a string numérica para double
    if (fim == copia) {                                 // Se nenhum caráter numérico foi lido:
        return false;                                   // Devolve false (conversão falhou)
    }
    *saida = valor;                                     // Guarda o valor convertido no endereço apontado por 'saida'
    return true;                                        // Indica que a conversão foi bem-sucedida
}

bool carregar_csv(const char *caminho_ficheiro, ColecaoRegistos *colecao) { // Abre e lê o ficheiro CSV para a coleção dinâmica
    if (caminho_ficheiro == NULL || colecao == NULL) {  // Valida se os ponteiros recebidos não são nulos
        return false;                                   // Devolve false se algum ponteiro for inválido
    }

    FILE *fp = fopen(caminho_ficheiro, "r");            // Abre o ficheiro CSV em modo de leitura ("r")
    if (fp == NULL) {                                   // Verifica se houve erro ao abrir o ficheiro (não existe, caminho errado, etc.)
        perror("Erro ao abrir o ficheiro CSV");           // Imprime a mensagem de erro do sistema operativo
        return false;                                   // Devolve false para o chamador saber que falhou
    }

    char linha[1024];                                   // Buffer para guardar cada linha inteira lida do ficheiro

    if (fgets(linha, sizeof(linha), fp) == NULL) {      // Lê e ignora a primeira linha (cabeçalho das colunas)
        fclose(fp);                                     // Fecha o ficheiro antes de sair se estiver vazio ou ilegível
        return false;                                   // Devolve false pois não há linhas de dados após o cabeçalho
    }

    while (fgets(linha, sizeof(linha), fp) != NULL) {    // Lê cada linha de dados até ao fim do ficheiro (EOF)
        linha[strcspn(linha, "\r\n")] = '\0';           // Remove '\n' ou '\r\n' do final da linha

        if (linha[0] == '\0') {                         // Ignora linhas completamente vazias
            continue;                                   // Salta para a próxima iteração do ciclo while
        }

        char *col_data = strtok(linha, ";");            // Coluna 0: Date (ex: "10/03/2004")
        char *col_hora = strtok(NULL, ";");             // Coluna 1: Time (ex: "18.00.00")
        char *col_co   = strtok(NULL, ";");             // Coluna 2: CO(GT)

        strtok(NULL, ";");                              // Coluna 3: PT08.S1(CO) (ignora)
        strtok(NULL, ";");                              // Coluna 4: NMHC(GT) (ignora)
        strtok(NULL, ";");                              // Coluna 5: C6H6(GT) (ignora)
        strtok(NULL, ";");                              // Coluna 6: PT08.S2(NMHC) (ignora)

        char *col_nox  = strtok(NULL, ";");             // Coluna 7: NOx(GT)

        strtok(NULL, ";");                              // Coluna 8: PT08.S3(NOx) (ignora)
        strtok(NULL, ";");                              // Coluna 9: NO2(GT) (ignora)
        strtok(NULL, ";");                              // Coluna 10: PT08.S4(NO2) (ignora)
        strtok(NULL, ";");                              // Coluna 11: PT08.S5(O3) (ignora)

        char *col_temp = strtok(NULL, ";");             // Coluna 12: T (Temperatura)

        if (col_data == NULL || col_hora == NULL || col_co == NULL || col_nox == NULL || col_temp == NULL) { // Garante que existem todas as colunas pedidas
            continue;                                   // Ignora linhas incompletas ou só com separadores ';'
        }

        RegistoAr reg;                                  // Cria uma estrutura temporária para preencher com os dados da linha
        snprintf(reg.data_hora, sizeof(reg.data_hora), "%s %s", col_data, col_hora); // Junta data e hora garantindo o '\0' no fim

        if (!converter_double(col_co, &reg.co) ||       // Converte CO(GT) de texto para double
            !converter_double(col_nox, &reg.nox) ||     // Converte NOx(GT) de texto para double
            !converter_double(col_temp, &reg.temperatura)) { // Converte Temperatura (T) de texto para double
            continue;                                   // Salta a linha se algum dos valores numéricos for inválido
        }

        if (reg.co <= -200.0 || reg.nox <= -200.0 || reg.temperatura <= -200.0) { // Deteta valores sentinela (-200) de falha do sensor
            continue;                                   // Ignora leituras inválidas para não distorcer as estatísticas
        }

        reg.estado = classificar_co(reg.co);            // Classifica a qualidade do ar (SEGURO / ALERTA / PERIGO) segundo o CO

        if (!adicionar_registo(colecao, reg)) {         // Adiciona à coleção dinâmica (duplicando capacidade via realloc se cheio)
            fclose(fp);                                 // Fecha o ficheiro antes de sair em caso de falha de memória
            return false;                               // Devolve false se não foi possível alocar mais memória
        }
    }

    fclose(fp);                                         // Fecha o ficheiro CSV após terminar de ler todas as linhas
    return true;                                        // Devolve true indicando que o carregamento terminou bem
}

bool exportar_relatorio_anomalias(const char *caminho_saida, const ColecaoRegistos *colecao, double limite_inferior, double limite_superior) { // Exporta anomalias para novo ficheiro
    if (caminho_saida == NULL || colecao == NULL || colecao->itens == NULL) { // Valida ponteiros e dados disponíveis
        return false;                                   // Devolve false se os parâmetros forem inválidos
    }

    FILE *out = fopen(caminho_saida, "w");              // Abre (ou cria) o ficheiro de saída em modo de escrita ("w")
    if (out == NULL) {                                  // Verifica se falhou a criação/abertura do ficheiro de destino
        perror("Erro ao criar o ficheiro de relatorio"); // Mostra a mensagem de erro do sistema
        return false;                                   // Devolve false se não for possível escrever
    }

    fprintf(out, "RELATORIO DE ANOMALIAS (OUTLIERS) - QUALIDADE DO AR\n"); // Escreve o título do relatório no ficheiro
    fprintf(out, "Limites considerados: [%.2f ; %.2f]\n\n", limite_inferior, limite_superior); // Regista os limites usados
    fprintf(out, "Data/Hora;CO;Temperatura;NOx;Estado\n"); // Escreve o cabeçalho das colunas no ficheiro exportado

    size_t contador_anomalias = 0;                      // Conta quantos registos anómalos foram escritos no relatório
    for (size_t i = 0; i < colecao->total; i++) {       // Percorre todos os registos armazenados na coleção dinâmica
        const RegistoAr *r = &colecao->itens[i];       // Aponta para o registo atual em modo de leitura
        if (r->co < limite_inferior || r->co > limite_superior) { // Verifica se o CO está fora do intervalo normal
            fprintf(out, "%s;%.2f;%.2f;%.2f;%d\n",       // Escreve os dados do registo anómalo no ficheiro
                    r->data_hora, r->co, r->temperatura, r->nox, (int)r->estado); // Passa os campos correspondentes
            contador_anomalias++;                       // Incrementa o total de anomalias detetadas
        }
    }

    fprintf(out, "\nTotal de anomalias registadas: %zu\n", contador_anomalias); // Escreve o resumo final no ficheiro
    fclose(out);                                        // Fecha o ficheiro de escrita para garantir que tudo é gravado em disco
    return true;                                        // Devolve true indicando sucesso na exportação
}