#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "registro.h"

void print_registro(const Registro *r) {
    if (r == NULL) return;

    printf("ID: %ld | Nota: %.2f | Estado: %s | Cidade: %s | Curso: %s\n",
           r->id, r->nota, r->estado, r->cidade, r->curso);
}

Registro lerRegistroLinha(const char *linha) {
    Registro r;
    char campo[100];

    // ID (colunas 1 a 8 -> índices 0 a 7)
    strncpy(campo, linha, 8);
    campo[8] = '\0';
    r.id = atol(campo);

    // Nota (colunas 10 a 14 -> índice 9 a 13)
    strncpy(campo, linha + 9, 5);
    campo[5] = '\0';
    r.nota = atof(campo);

    // Estado (colunas 16-17 -> índice 15 a 16)
    strncpy(r.estado, linha + 15, 2);
    r.estado[2] = '\0';

    // Cidade (colunas 19-68 -> índice 18 a 67)
    strncpy(r.cidade, linha + 18, 50);
    r.cidade[50] = '\0';

    // Curso (colunas 70-99 -> índice 69 a 98)
    strncpy(r.curso, linha + 69, 30);
    r.curso[30] = '\0';

    return r;
}


int compararNota(const void *a, const void *b) {
    const Registro *ra = (const Registro *)a;
    const Registro *rb = (const Registro *)b;

    if (ra->nota < rb->nota) return -1;
    if (ra->nota > rb->nota) return 1;
    return 0;
}
