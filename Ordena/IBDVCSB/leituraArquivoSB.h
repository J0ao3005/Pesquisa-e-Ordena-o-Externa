#ifndef LEITURAARQUIVOSB_H
#define LEITURAARQUIVOSB_H

#include <stdio.h>
#include <stdbool.h>

#define memorysize 20   // ajustar conforme a memória (n registros por bloco)
#define MAX_CIDADE 50
#define MAX_CURSO 30

typedef struct {
    char inscricao[9];          // 8 dígitos + '\0'
    float nota;                 // nota como float
    char estado[3];             // 2 letras + '\0'
    char cidade[MAX_CIDADE+1];  // +1 para '\0'
    char curso[MAX_CURSO+1];
} Aluno;

// lê até memorysize registros do arquivo `arquivo` em vetorDados
// retorna quantidade lida (0 → EOF)
int leituraDadosSB(FILE *arquivo, Aluno *vetorDados);

// lê UMA linha formatada (mesmo formato usado no fprintf) e preenche Aluno.
// retorna 1 se leu, 0 se EOF.
int readAlunoLineSB(FILE *arquivo, Aluno *a);

// escreve um aluno no arquivo (formato fixo)
void escreveAlunoSB(FILE *arquivo, const Aluno *a);

// verifica abertura (termina o programa se falhar)
void verificacaoAberturaSB(FILE *arquivo);

#endif // LEITURAARQUIVO_H
