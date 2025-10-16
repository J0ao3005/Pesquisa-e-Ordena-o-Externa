#ifndef QUICKSORT_EXT_H
#define QUICKSORT_EXT_H

#include "registro.h"
#include "metrica.h" // Caso tenha a struct Metricas definida nesse módulo
#include "leitura.h"


// Função principal que inicia o processo de ordenação externa por Quicksort
void quicksort_externo(char *arquivo, int quantidade, int situacao, int imprime);

// Função recursiva que executa o particionamento e chamada recursiva nos subarquivos
void quicksort_externo_recursivo(char *arquivo, int situacao, Metricas *stats);

// Particiona o arquivo de entrada em dois arquivos (menores e maiores) com base no pivô
void particionar_arquivo(char *arquivo_entrada, char *arquivo_menores, char *arquivo_maiores, float pivo, Metricas *stats);

// Seleciona um pivô a partir dos primeiros registros lidos
float selecionar_pivo(char *arquivo, int situacao, Metricas *stats);

// Mescla os arquivos ordenados recursivamente e gera a saída final ordenada
void mesclar_arquivos(char *arquivo_saida, char *arquivo1, char *arquivo2, int situacao, Metricas *stats);

// Troca dois registros na memória (com atualização das métricas, se necessário)
void troca(Registro *a, Registro *b, Metricas *stats);

// Remove arquivos temporários gerados durante o processo
void limpar_arquivos_temporarios();

#endif // QUICKSORT_EXT_H
