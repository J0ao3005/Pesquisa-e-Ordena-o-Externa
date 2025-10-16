#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include "ordenacao.h"

// Declaração antecipada das funções
static int particiona(Aluno *v, int p, int r, int *);
void trocaIB(Aluno *a, Aluno *b);

void trocaIB(Aluno *a, Aluno *b) {
    Aluno temp = *a;
    *a = *b;
    *b = temp;
}

void quickSort(Aluno *v, int tam, int *comparacoes) {
    quickRec(v, 0, tam - 1, comparacoes);
}

void quickRec(Aluno *v, int p, int r, int *comparacoes) {
    if (p >= r) 
        return;
    int q = particiona(v, p, r, comparacoes);
    quickRec(v, p, q - 1, comparacoes);
    quickRec(v, q + 1, r, comparacoes);
}

static int particiona(Aluno *v, int p, int r, int *comparacoes) {
    // Pivô é o último elemento
    float nota_pivo = v[r].nota;
    int i = p - 1;

    for (int j = p; j < r; j++) {
        (*comparacoes)++;
        // Ordena por nota (decrescente: maiores notas primeiro)
        if (v[j].nota <= nota_pivo) {
            i++;
            if (i != j) {
                trocaIB(&v[i], &v[j]);
            }
        }
    }
    
    // Coloca o pivô na posição correta
    i++;
    if (i != r) {
        trocaIB(&v[i], &v[r]);
    }
    return i;
}