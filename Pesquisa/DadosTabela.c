// parte do código da main para realizar o tesste e pegar itenss da tabela


fclose(arq);

            // Reabre arquivo para experimento
            if (situacao == 1) arq = fopen("crescente.bin", "rb");
            else if (situacao == 2) arq = fopen("decrescente.bin", "rb");
            else arq = fopen("aleatorio.bin", "rb");

            if (!arq) {
                perror("Erro ao reabrir arquivo para experimento");
                return 1;
            }

            fseek(arq, 0, SEEK_SET);
            printf("Iniciando experimento automático com %d registros...\n", qtd);
            executarExperimentoArvoreBinaria(arq, qtd);
            fclose(arq);

// PArte da arvore binaria para pegar dados da tabela

void executarExperimentoArvoreBinaria(FILE *arquivoOrigem, int qtdRegistros) {
    FILE *arquivoAB = fopen("arvorebin_exp.bin", "wb+");
    if (!arquivoAB) {
        printf("Erro ao criar arvorebin_exp.bin\n");
        return;
    }

    tipoitem temp;
    NoArvore no;
    int totalTransferenciasConstrucao = 0;
    int totalComparacoesConstrucao = 0;

    // Inserção segura na árvore
    int pos = 0;
    while (pos < qtdRegistros && fread(&temp, sizeof(tipoitem), 1, arquivoOrigem) == 1) {
        no.chave = temp.chave;
        no.dado1 = temp.dado1;
        strcpy(no.dado2, temp.dado2);
        no.esquerda = no.direita = -1;
        no.indice = pos;

        fseek(arquivoAB, pos * sizeof(NoArvore), SEEK_SET);
        fwrite(&no, sizeof(NoArvore), 1, arquivoAB);

        if (pos > 0)
            inserirNaArvore(arquivoAB, 0, pos, &totalTransferenciasConstrucao, &totalComparacoesConstrucao);

        pos++;
    }

    fflush(arquivoAB);  // Garante que tudo foi escrito
    rewind(arquivoAB);

    // Proteção para quando qtdRegistros < 10
    int limiteChaves = qtdRegistros < 10 ? qtdRegistros : 10;

    int chavesBusca[10];
    for (int i = 0; i < limiteChaves; i++) {
        chavesBusca[i] = (i + 1) * (qtdRegistros / (limiteChaves + 1));
        if (chavesBusca[i] >= qtdRegistros)
            chavesBusca[i] = qtdRegistros - 1;
    }

    int totalTransferenciasBusca = 0;
    int totalComparacoesBusca = 0;
    double tempoTotalBusca = 0;

    for (int i = 0; i < limiteChaves; i++) {
        int t = 0, c = 0;
        clock_t ini = clock();
        buscarNaArvore(chavesBusca[i], arquivoAB, &t, &c);
        clock_t fim = clock();

        tempoTotalBusca += ((double)(fim - ini)) / CLOCKS_PER_SEC;
        totalTransferenciasBusca += t;
        totalComparacoesBusca += c;
    }

    fclose(arquivoAB);

    printf("\n--- Resultados para %d registros ---\n", qtdRegistros);
    printf("Transferências (pré-processamento): %d\n", totalTransferenciasConstrucao);
    printf("Comparações (pré-processamento): %d\n", totalComparacoesConstrucao);
    printf("Média Transferências (pesquisa): %.2f\n", totalTransferenciasBusca / (float)limiteChaves);
    printf("Média Comparações (pesquisa): %.2f\n", totalComparacoesBusca / (float)limiteChaves);
    printf("Tempo médio por busca: %.6f s\n", tempoTotalBusca / (float)limiteChaves);
}
