/*
 * Utilização de IA
 * Ferramenta: [nome da ferramenta]
 * Nível de Pensamento: [baixo/medio/alto]
 * Finalidade: explicação linha a linha da alocação dinâmica com malloc/realloc/free e enum
 * Partes afetadas: dados.c
 * Alterações realizadas pelo estudante: [descreve aqui as tuas adaptações e critérios de classificação]
 */

#include <stdlib.h>                                     // Inclui malloc, realloc e free para gestão de memória dinâmica
#include "dados.h"                                      // Inclui as declarações de estruturas e funções deste módulo

bool inicializar_colecao(ColecaoRegistos *c, size_t cap_inicial) { // Recebe ponteiro para ColecaoRegistos e capacidade inicial (ex: 50)
    if (c == NULL || cap_inicial == 0) {                // Garante que o ponteiro é válido e a capacidade inicial é positiva
        return false;                                   // Devolve false se os parâmetros forem inválidos
    }

    c->itens = malloc(cap_inicial * sizeof(RegistoAr)); // Reserva na heap espaço para 'cap_inicial' estruturas RegistoAr
    if (c->itens == NULL) {                             // Verifica se o malloc falhou (falta de memória)
        c->total = 0;                                   // Mantém o contador de registos a 0
        c->capacidade = 0;                              // Mantém a capacidade a 0 porque não houve alocação
        return false;                                   // Indica que a inicialização falhou
    }

    c->total = 0;                                       // Começa sem registos inseridos (0 elementos)
    c->capacidade = cap_inicial;                        // Guarda a capacidade alocada (ex: 50)
    return true;                                        // Indica que a coleção foi inicializada com sucesso
}

bool adicionar_registo(ColecaoRegistos *c, RegistoAr novo) { // Tenta inserir 'novo' na coleção apontada por 'c'
    if (c == NULL) {                                    // Protege contra ponteiro nulo
        return false;                                   // Devolve false se não houver coleção válida
    }

    if (c->total == c->capacidade) {                    // Verifica se o array dinâmico atingiu a capacidade máxima atual
        size_t nova_cap = (c->capacidade == 0) ? 50 : c->capacidade * 2; // Duplica a capacidade atual (ou usa 50 se for 0)
        RegistoAr *tmp = realloc(c->itens, nova_cap * sizeof(RegistoAr)); // Usa ponteiro temporário para não perder c->itens se falhar
        if (tmp == NULL) {                              // Se o realloc falhar, o bloco antigo em c->itens continua intacto
            return false;                               // Devolve false sem corromper os dados já guardados
        }
        c->itens = tmp;                                 // Atualiza o ponteiro da coleção para o novo bloco redimensionado
        c->capacidade = nova_cap;                       // Atualiza a capacidade registada para o novo tamanho
    }

    c->itens[c->total] = novo;                          // Copia a estrutura 'novo' para a próxima posição livre do array
    c->total++;                                         // Incrementa o total de registos armazenados
    return true;                                        // Indica que o registo foi adicionado com sucesso
}

void libertar_colecao(ColecaoRegistos *c) {             // Liberta toda a memória dinâmica associada à coleção
    if (c == NULL) {                                    // Evita desreferenciar um ponteiro nulo
        return;                                         // Termina a função em segurança
    }

    free(c->itens);                                     // Devolve ao sistema operativo a memória alocada com malloc/realloc
    c->itens = NULL;                                    // Evita dangling pointer (ponteiro pendente após free)
    c->total = 0;                                       // Repõe o número de registos a zero
    c->capacidade = 0;                                  // Repõe a capacidade a zero
}

EstadoQualidade classificar_co(double co) {             // Avalia o valor de CO e devolve um EstadoQualidade
    if (co < 0.0) {                                     // Trata valores inválidos/negativos (ex: leituras em falta no dataset)
        return ESTADO_SEGURO;                           // Ajusta este critério conforme o que o grupo decidir para valores inválidos
    }
    if (co <= 2.0) {                                    // Limiar de exemplo para nível seguro (confirma com os dados do vosso CSV)
        return ESTADO_SEGURO;                           // Devolve ESTADO_SEGURO se dentro do limite baixo
    }
    if (co <= 5.0) {                                    // Limiar de exemplo para nível de alerta
        return ESTADO_ALERTA;                           // Devolve ESTADO_ALERTA se intermédio
    }
    return ESTADO_PERIGO;                               // Acima do limiar de alerta, classifica como ESTADO_PERIGO
}