#define _POSIX_C_SOURCE 199309L //Funcao para calculo de temp (execucao)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <limits.h>

#include "IBDVC.h"
#include "leituraArquivo.h"
#include "ordenacao.h"

static char nomesFitas[NUM_FITAS][16];

//---------- Inicio Intercalacao ----------//
void startIntercalacao(char *arquivo, int *leitura, int *escrita, int *comparacoes, int quantidade) {
    FILE *fR = fopen(arquivo, "r");
    verificacaoAbertura(fR);

    //prepara nomes das fitas
    for (int i = 0; i < NUM_FITAS; i++) {
        snprintf(nomesFitas[i], sizeof(nomesFitas[i]), "fita%d.txt", i+1);
    }

    int metade = NUM_FITAS / 2; //numero de fitas de origem /destino

    //abre as fitas de escrita iniciais
    FILE *fPrimeiras[metade];
    for (int i = 0; i < metade; i++) {
        fPrimeiras[i] = fopen(nomesFitas[i], "w");
        verificacaoAbertura(fPrimeiras[i]);
    }

    //Alocacao do vetor "Alunos" para leitura dos blocos
    Aluno *alunos = (Aluno *) malloc(sizeof(Aluno) * memorysize);
    if (!alunos) {
        for (int i = 0; i < metade; i++) if (fPrimeiras[i]) fclose(fPrimeiras[i]); //Desalocando memoria em caso de erro
        fclose(fR);
        return;
    }
    //Preenche arquivos (Inicialmente ordenados)
    int contadorBlocos = 0;
    long long restante = (quantidade > 0) ? (long long) quantidade : -1LL;

while (true) {
    int qnt = 0;
    for (int i = 0; i < memorysize; i++) {
        if (restante == 0) break;              // já li tudo o que queria
        if (readAlunoLine(fR, &alunos[i], leitura)) {
            qnt++;
            if (restante > 0) restante--;     // decrementa o limite se houver
        } else {
            // EOF ou erro de leitura — encerra o preenchimento do bloco
            break;
        }
    }

    if (qnt == 0) break; // nada lido 

        quickSort(alunos, qnt, comparacoes);

        int indice = contadorBlocos % metade;
        for (int i = 0; i < qnt; i++) {
            escreveAluno(fPrimeiras[indice], &alunos[i], escrita);
        }
        contadorBlocos++;

        if (restante == 0) break; // já li a quantidade desejada, pare de preencher
    }

    free(alunos);
    for (int i = 0; i < metade; i++) fclose(fPrimeiras[i]);
    fclose(fR);

    int bloco = memorysize; 

    //Vetor de nomes para manipular trocas de papeis entre fases
    char *origens[metade];
    char *destinos[metade];

    //Colocando fitas nos seus correspondentes (20 de origem / 20 de destino)
    for (int i = 0; i < metade; i++) {
        origens[i] = nomesFitas[i];
        destinos[i] = nomesFitas[i + metade];
    }

    while (true) {
        int runs = faseIntercalacaoList(origens, destinos, metade, bloco, leitura, escrita, comparacoes);
        //Nenhuma run feita
        if (runs == 0) {
            
            FILE *f = fopen(nomesFitas[0], "w");
            if (f) fclose(f);
            break;
        }
        //Uma run feita, copia dados (resultado) para fita 1
        if (runs == 1) {
            
            if (strcmp(destinos[0], nomesFitas[0]) != 0) {
                copiaArquivo(destinos[0], nomesFitas[0]);
            }
            break;
        }

        //Inversao dos papeis (Destino = Origem, Origem = Destino)
        for (int i = 0; i < metade; i++) {
            char *tmp = origens[i];
            origens[i] = destinos[i];
            destinos[i] = tmp;
        }

        bloco *= 2;
    }
}

int faseIntercalacaoList(char **origens, char **destinos, int k, int bloco, int *leitura, int *escrita, int *comparacoes) {
    //abre arquivos de destino 
    FILE *arquivosDestino[k];
    for (int i = 0; i < k; i++) {
        arquivosDestino[i] = fopen(destinos[i], "w");
        verificacaoAbertura(arquivosDestino[i]);
    }

    int indiceDestino = 0;
    int totalDeRuns = 0;

    //processa pares de fitas de origem
    for (int s = 0; s < k; s += 2) {
        FILE *fitaA = fopen(origens[s], "r");
        FILE *fitaB = fopen(origens[s+1], "r");
        if (!fitaA && !fitaB) continue;
        verificacaoAbertura(fitaA);
        verificacaoAbertura(fitaB);

        while (true) {
            //Inicia um novo run de cada fita
            Aluno alunoA, alunoB;
            int temA = 0, temB = 0;
            int contA = 0, contB = 0;

            //tenta ler um registro da fita A
            if (contA < bloco) {
                if (readAlunoLine(fitaA, &alunoA, leitura)) {
                    temA = 1;
                    contA = 1;
                }
            }

            //tenta ler um registro da fita B
            if (contB < bloco) {
                if (readAlunoLine(fitaB, &alunoB, leitura)) {
                    temB = 1;
                    contB = 1;
                }
            }

            //se ambas sem dados, acabou
            if (!temA && !temB) break;

            // escolhe destino para este run 
            FILE *saidaAtual = arquivosDestino[indiceDestino];
            indiceDestino = (indiceDestino + 1) % k;
            totalDeRuns++;

            //merge de ate bloco registros de cada run 
            while (temA || temB) {
                if (!temA) {
                    //apenas B remanescente
                    escreveAluno(saidaAtual, &alunoB, escrita);
                    temB = 0;
                    if (contB < bloco && readAlunoLine(fitaB, &alunoB, leitura)) {
                        temB = 1;
                        contB++;
                    }
                } else if (!temB) {
                    //apenas A remanescente
                    escreveAluno(saidaAtual, &alunoA, escrita);
                    temA = 0;
                    if (contA < bloco && readAlunoLine(fitaA, &alunoA, leitura)) {
                        temA = 1;
                        contA++;
                    }
                } else {
                    //comparar e escrever menor
                    (*comparacoes)++;
                    if (cmpAlunoRun(&alunoA, &alunoB) <= 0) {
                        escreveAluno(saidaAtual, &alunoA, escrita);
                        temA = 0;
                        if (contA < bloco && readAlunoLine(fitaA, &alunoA, leitura)) {
                            temA = 1;
                            contA++;
                        }
                    } else {
                        escreveAluno(saidaAtual, &alunoB, escrita);
                        temB = 0;
                        if (contB < bloco && readAlunoLine(fitaB, &alunoB, leitura)) {
                            temB = 1;
                            contB++;
                        }
                    }
                }
            }
            //terminou um bloco mesclado 
        }

        fclose(fitaA);
        fclose(fitaB);
    }

    for (int i = 0; i < k; i++) {
        fclose(arquivosDestino[i]);
    }
    return totalDeRuns;
}

//---------- Funcoes Auxiliares ----------//
//Copia dados para uma fita especifica
void copiaArquivo(char *origem, char *destino) {
    FILE *fo = fopen(origem, "r");
    FILE *fd = fopen(destino, "w");
    if (!fo || !fd) {
        if (fo) fclose(fo);
        if (fd) fclose(fd);
        return;
    }
    char buf[1024];
    while (fgets(buf, sizeof(buf), fo) != NULL) fputs(buf, fd);
    fclose(fo);
    fclose(fd);
}

//Compara nota, se empatar, verifica inscricao
int cmpAlunoRun(Aluno *a, Aluno *b) {
    if (a->nota < b->nota) return -1;
    if (a->nota > b->nota) return 1;
    return strcmp(a->inscricao, b->inscricao);
}

//---------- MENU Execucao ----------//
void IBDVC_QUICK(char *arquivo, int quantidade, int imprimir) {
    // Verificação quantidade de argumentos
    struct timespec t_inicio, t_fim; // Variaveis para armazenar o tempo

    // Marca o tempo inicial
    clock_gettime(CLOCK_MONOTONIC, &t_inicio);
    //Variaveis para marcar quantidade de acessos, escrita e comparacoes
    int escrita = 0, leitura = 0, comparacoes = 0;

    // Executa a intercalação
    startIntercalacao(arquivo, &leitura, &escrita, &comparacoes, quantidade); 

    // Marca o tempo final
    clock_gettime(CLOCK_MONOTONIC, &t_fim); 

    // Calcula o tempo decorrido em segundos e nanossegundos
    unsigned long long inicio_ns = t_inicio.tv_sec * 1000000000ULL + t_inicio.tv_nsec;
    unsigned long long fim_ns    = t_fim.tv_sec    * 1000000000ULL + t_fim.tv_nsec;
    unsigned long long tempo_ns  = fim_ns - inicio_ns;

    if(imprimir > 0)
        imprimirFita1();
    printf("Tempo total de execucao: %.6f segundos\nLeituras: %d\nEscritas: %d\nComparacoes: %d\n", tempo_ns / 1e9, leitura, escrita, comparacoes);
}

void imprimirFita1() {
    FILE *f = fopen("fita1.txt", "r");
    if (!f) {
        printf("Erro ao abrir fita1.txt\n");
        return;
    }

    Aluno a;
    int leitura = 0;

    printf("Conteudo da fita1.txt:\n");
    while (readAlunoLine(f, &a, &leitura)) {
        printf("%-8s %05.1f %-2s %-50s %-30s\n",
               a.inscricao,
               a.nota,
               a.estado,
               a.cidade,
               a.curso);
    }

    fclose(f);
}