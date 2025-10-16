#ifndef IBDVC_H 
#define IBDVC_H

#include "leituraArquivo.h"

// Constante para numero de fitas
#define NUM_FITAS 40

// Funcoes
void startIntercalacao(char *, int *, int *, int *, int); // Inicia a intercalacao
void copiaArquivo(char *, char *);
int cmpAlunoRun(Aluno *, Aluno *);
int faseIntercalacaoList(char **, char **, int, int, int *, int *, int *);

//Menu execucao
void IBDVC_QUICK(char *, int, int);

//Impressao
void imprimirFita1();

#endif // IBDVC_H
