#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <ctype.h>
#include "registro.h"

typedef struct pagina {
    tipoitem itens[100];
} pagina;

typedef struct livro {
    pagina* paginas;
}Livro;

void pesquisaSequencialIndexada(const char *nomeArquivo, long chave, int situacao, long *nTransferenciaPre, long *nTransferencia, long *nComparacoes) {
    FILE* arq = fopen(nomeArquivo, "rb");
    if(arq == NULL) {
        printf("Arquivo inexistente!\n");
        return;
    }

    fseek(arq, 0, SEEK_END);
    long tamanhoArquivo = ftell(arq);
    int qntdItens = tamanhoArquivo / sizeof(tipoitem);
    int qntdPaginas = ceil((double)qntdItens / ITENSPAGINA);
    rewind(arq);

    Livro l = { 0 };
    l.paginas = calloc(qntdPaginas, sizeof(pagina));
    if (l.paginas == NULL) {
        printf("Erro de memória!\n");
        fclose(arq);
        return;
    }

    tipoitem item;
    int i = 0;

    while (fread(&item, sizeof(item), 1, arq) == 1 && i < qntdPaginas) {
        l.paginas[i++].itens[0] = item;
        fseek(arq, sizeof(tipoitem) * (ITENSPAGINA - 1), SEEK_CUR);
        (*nTransferenciaPre)++;
    }

    // Busca na tabela de páginas
    switch (situacao) {
        case 1: // Ordem crescente
            if (l.paginas[0].itens[0].chave > chave) {
                (*nComparacoes)++;
                printf("Não há uma chave correspondente no arquivo!\n");
                free(l.paginas);
                fclose(arq);
                return;
            }
            for (i = 0; i < qntdPaginas; i++) {
                (*nComparacoes)++;
                if (l.paginas[i].itens[0].chave == chave) {
                    i++;
                    break;
                } else if (l.paginas[i].itens[0].chave > chave) {
                    break;
                }
            }
            i--;
            (*nComparacoes)--;
            break;

        case 2: // Ordem decrescente
            if (l.paginas[0].itens[0].chave < chave) {
                (*nComparacoes)++;
                printf("Não há uma chave correspondente no arquivo!\n");
                free(l.paginas);
                fclose(arq);
                return;
            }
            for (i = 0; i < qntdPaginas; i++) {
                (*nComparacoes)++;
                if (l.paginas[i].itens[0].chave == chave) {
                    i++;
                    break;
                } else if (l.paginas[i].itens[0].chave < chave) {
                    break;
                }
            }
            i--;
            (*nComparacoes)--;
            break;

        default:
            printf("Situação inválida!\n");
            free(l.paginas);
            fclose(arq);
            return;
    }

    fseek(arq, sizeof(tipoitem) * i * ITENSPAGINA, SEEK_SET);

    (*nTransferencia)++;
    int count = 0;
    while ((fread(&item, sizeof(item), 1, arq) == 1) && (count < ITENSPAGINA)) {
        (*nTransferenciaPre)++;
        l.paginas[i].itens[count++] = item;
    }

    for (int k = 0; k < count; k++) {
        (*nComparacoes)++;
        if (l.paginas[i].itens[k].chave == chave) {
            printf("----------------------------------------------\n");
            printf("Item encontrado\n");
            printf("Detalhes ['%d', '%ld', '%s', '%s']\n", 
                   l.paginas[i].itens[k].chave, 
                   l.paginas[i].itens[k].dado1, 
                   l.paginas[i].itens[k].dado2, 
                   l.paginas[i].itens[k].dado3);
            printf("----------------------------------------------\n");
            free(l.paginas);
            fclose(arq);
            return;
        }
    }

    printf("Não há uma chave correspondente no arquivo!\n");
    free(l.paginas);
    fclose(arq);
}
