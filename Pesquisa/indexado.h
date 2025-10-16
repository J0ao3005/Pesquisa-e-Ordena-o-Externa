#ifndef INDEXADO_H
#define INDEXADO_H

#include <stdio.h>
#include "registro.h"

/*
 * Realiza a pesquisa sequencial indexada.
 * nomeArquivo Caminho do arquivo bin.
 * qtdRegistros Número de registros a considerar.
 * chave Chave a ser buscada.
 * situacao 1 para crescente, 2 para decrescente.
 * nTransfPre Ponteiro para transferências de pré-processamento.
 * nTransfBusca Ponteiro para transferências da busca.
 * nComp Ponteiro para número de comparações.
 */

int pesquisaSequencial(const char *nomeArquivo, int qtdRegistros, int chave, int situacao, int *nTransfPre, int *nTransfBusca, int *nComp);

#endif
