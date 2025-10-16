#include <stdio.h>
#include <stdlib.h>
#include "arvoreB.h"

void Inicializa(TipoApontador *Arvore) {
    *Arvore = NULL;
}

int PesquisaAB(int chave, TipoApontador Ap, int *comparacoes) {
    long i = 1;
    if (Ap == NULL) return 0;

    while (i < Ap->n && chave > Ap->r[i - 1].chave) {
        i++;
        (*comparacoes)++;
    }
    (*comparacoes)++;

    if (chave == Ap->r[i - 1].chave)
        return 1;

    if (chave < Ap->r[i - 1].chave)
        return PesquisaAB(chave, Ap->p[i - 1], comparacoes);
    else
        return PesquisaAB(chave, Ap->p[i], comparacoes);
}

void InsereNaPagina(TipoApontador Ap, tipoitem Reg, TipoApontador ApDir)
{
    short NaoAchouPosicao = (Ap->n > 0);
    int k = Ap->n;

    while (NaoAchouPosicao) {
        if (Reg.chave >= Ap->r[k - 1].chave) {
            NaoAchouPosicao = 0;
        } else {
            Ap->r[k] = Ap->r[k - 1];
            Ap->p[k + 1] = Ap->p[k];
            k--;
            if (k < 1) NaoAchouPosicao = 0;
        }
    }

    Ap->r[k] = Reg;
    Ap->p[k + 1] = ApDir;
    Ap->n++;
}

void InsereAB(tipoitem Reg, TipoApontador *Ap, int *comparacoes) {
    short Cresceu;
    tipoitem RegRetorno;
    TipoApontador ApRetorno;

    InsAB(Reg, *Ap, &Cresceu, &RegRetorno, &ApRetorno, comparacoes);

    if (Cresceu) {
        TipoApontador ApTemp = malloc(sizeof(TipoPagina));
        ApTemp->n = 1;
        ApTemp->r[0] = RegRetorno;
        ApTemp->p[0] = *Ap;
        ApTemp->p[1] = ApRetorno;
        *Ap = ApTemp;
    }
}

void InsAB(tipoitem Reg, TipoApontador Ap, short *Cresceu, tipoitem *RegRetorno, TipoApontador *ApRetorno, int *comparacoes) {
    long i = 1, j;
    TipoApontador ApTemp;

    if (Ap == NULL) {
        *Cresceu = 1;
        *RegRetorno = Reg;
        *ApRetorno = NULL;
        return;
    }

    while (i < Ap->n && Reg.chave > Ap->r[i - 1].chave) {
        i++;
        (*comparacoes)++;
    }

    (*comparacoes)++;

    if (Reg.chave == Ap->r[i - 1].chave) {
        *Cresceu = 0;
        return;
    }

    if (Reg.chave < Ap->r[i - 1].chave) i--;

    InsAB(Reg, Ap->p[i], Cresceu, RegRetorno, ApRetorno, comparacoes);
    if (!*Cresceu) return;

    if (Ap->n < MM) {
        InsereNaPagina(Ap, *RegRetorno, *ApRetorno);
        *Cresceu = 0;
        return;
    }

    ApTemp = malloc(sizeof(TipoPagina));
    ApTemp->n = 0;
    ApTemp->p[0] = NULL;

    if (i < M + 1) {
        InsereNaPagina(ApTemp, Ap->r[MM - 1], Ap->p[MM]);
        Ap->n--;
        InsereNaPagina(Ap, *RegRetorno, *ApRetorno);
    } else {
        InsereNaPagina(ApTemp, *RegRetorno, *ApRetorno);
    }

    for (j = M + 2; j <= MM; j++)
        InsereNaPagina(ApTemp, Ap->r[j - 1], Ap->p[j]);

    Ap->n = M;
    ApTemp->p[0] = Ap->p[M + 1];
    *RegRetorno = Ap->r[M];
    *ApRetorno = ApTemp;
}

void limpar(TipoApontador Ap) {
    if (Ap != NULL) {
        for (int i = 0; i <= Ap->n; i++)
            limpar(Ap->p[i]);
        free(Ap);
    }
}
