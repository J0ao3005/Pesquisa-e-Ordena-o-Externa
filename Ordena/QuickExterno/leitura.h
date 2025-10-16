#ifndef LEITURA_H
#define LEITURA_H

#include "registro.h"

/**
 * Carrega os n primeiros registros do arquivo de entrada para o vetor.
 * @param nomeArquivo Nome do arquivo de origem.
 * @param vetor Vetor onde os registros serão armazenados.
 * @param n Quantidade de registros a carregar.
 * @return Quantidade realmente lida.
 */
int carregarRegistros(const char *nomeArquivo, Registro *vetor, int n);

/**
 * Salva n registros em um arquivo texto.
 * @param nomeArquivo Nome do arquivo destino.
 * @param vetor Vetor de registros.
 * @param n Quantidade de registros a salvar.
 */
void salvarRegistros(const char *nomeArquivo, Registro *vetor, int n);

/**
 * Gera um novo arquivo com os n primeiros registros ordenados de forma
 * ascendente, descendente ou aleatória com base nas notas.
 * @param entrada Nome do arquivo de entrada (ex: PROVAO.TXT).
 * @param saida Nome do novo arquivo de saída.
 * @param n Quantidade de registros a considerar.
 * @param modo 1 = ascendente, 2 = descendente, 3 = aleatório.
 */
void gerarArquivoOrdenado(const char *entrada, const char *saida, int n, int modo);

int contar_registros(char *arquivo);


#endif // LEITURA_H
