#include <stdio.h>
#include <stdlib.h>
#include <string.h>
//Includes IBDVC utilizando quick
#include "IBDVC-Quick/IBDVC.h"
#include "IBDVC-Quick/ordenacao.h"
#include "IBDVC-Quick/leituraArquivo.h"
//Include quickSort externo
#include "QuickExterno/quicksort_ext.h"

#include "IBDVCSB/IBDVCSBexec.h"

int main(int argc, char *argv[]) {
    if (argc < 4) {
        printf("Uso: %s <metodo> <quantidade> <situacao> [-P]\n", argv[0]);
        printf("Metodo: 1 - IBDVC-quickSort | 2 - IBDVC selecao por substituicao | 3 - QuickSort\n");
        printf("Situacao: 1 - Crescente | 2 - Decrescente | 3 - Aleatorio\n");
        printf("Opcional: -P para imprimir\n");
        return 1;
    }

    int metodo = atoi(argv[1]);
    int quantidade = atoi(argv[2]);
    int situacao = atoi(argv[3]);
    int imprimir = 0;

    if (argc >= 5 && strcmp(argv[4], "-P") == 0) {
        imprimir = 1;
    }

    char testeCrescente[] = "crescente.txt";
    char testeDecrescente[] = "decrescente.txt";
    char testeAleatorio[] = "aleatorio.txt";
    char caminho[40] = "Testes/";

    switch (metodo) {
        case 1:
            if (situacao == 1)
                strcat(caminho, testeCrescente);
            else if (situacao == 2)
                strcat(caminho, testeDecrescente);
            else
                strcat(caminho, testeAleatorio);
            IBDVC_QUICK(caminho, quantidade, imprimir);
            break;
        case 2:
            if (situacao == 1)
                strcat(caminho, testeCrescente);
            else if (situacao == 2)
                strcat(caminho, testeDecrescente);
            else
                strcat(caminho, testeAleatorio);
            quicksort_externo(caminho, quantidade, situacao, imprimir);
            break;
        case 3:
            if (situacao == 1)
                strcat(caminho, testeCrescente);
            else if (situacao == 2)
                strcat(caminho, testeDecrescente);
            else
                strcat(caminho, testeAleatorio);
            executaIBDVCSB(quantidade, imprimir, caminho);
            break;
        default:
            printf("Metodo invalido!\n");
            return 1;
    }

    return 0;
}