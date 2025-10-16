#ifndef METRICAS_H
#define METRICAS_H

#include <time.h>

typedef struct {
    long comparacoes;
    long leituras;
    long escritas;
    clock_t inicio;
    clock_t fim;
} Metricas;

/**
 * Inicializa a struct de métricas com zero e salva o tempo inicial.
 */
void iniciar_metricas(Metricas *m);

/**
 * Finaliza as métricas salvando o tempo final.
 */
void finalizar_metricas(Metricas *m);

/**
 * Imprime as métricas no terminal.
 */
void imprimir_metricas(const Metricas *m);

/**
 * Incrementa o contador de comparações.
 */
void contar_comparacao(Metricas *m);

/**
 * Incrementa o contador de leituras.
 */
void contar_leitura(Metricas *m);

/**
 * Incrementa o contador de escritas.
 */
void contar_escrita(Metricas *m);

#endif // METRICAS_H
