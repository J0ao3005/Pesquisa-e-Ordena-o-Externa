#ifndef HEAP_H
#define HEAP_H

#include "leituraArquivoSB.h"

// Estrutura de item no heap
typedef struct {
    Aluno dado;
    int ativo; // 1 = pertence ao run atual, 0 = pertence ao próximo run
} HeapItem;

// Compara dois Aluno (por nota crescente, depois inscrição)
int cmpAlunoRunSB(const Aluno *a, const Aluno *b);

// Compara dois HeapItem (usa cmpAlunoRunSB)
int cmpHeap(const HeapItem *a, const HeapItem *b);

// Ajusta subárvore para manter propriedade do heap mínimo
void heapify(HeapItem *heap, int n, int i);

// Constrói o heap a partir de um vetor
void constroiHeap(HeapItem *heap, int n);

#endif // HEAP_H
