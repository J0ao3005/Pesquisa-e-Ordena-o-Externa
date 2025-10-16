#ifndef ARVOREB_H
#define ARVOREB_H

#include "registro.h"

typedef struct TipoPagina* TipoApontador;

typedef struct TipoPagina {
    short n;
    tipoitem r[MM];
    TipoApontador p[MM + 1];
} TipoPagina;

void Inicializa(TipoApontador *Arvore);
int PesquisaAB(int chave, TipoApontador Ap, int *comparacoes);
void InsereNaPagina(TipoApontador Ap, tipoitem Reg, TipoApontador ApDir);
void InsAB(tipoitem Reg, TipoApontador Ap, short *Cresceu, tipoitem *RegRetorno, TipoApontador *ApRetorno, int *comparacoes);
void InsereAB(tipoitem Reg, TipoApontador *Ap, int *comparacoes);
void limpar(TipoApontador Ap);

#endif
