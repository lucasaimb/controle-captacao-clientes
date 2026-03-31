#include "pilha_arquivados.h"

#include <stdio.h>
#include <stdlib.h>

void inicializarPilhaArquivados(PilhaArquivados *pilha) {
    pilha->topo = NULL;
    pilha->tamanho = 0;
}

void empilharArquivado(PilhaArquivados *pilha, Cliente cliente) {
    NoPilha *novo = (NoPilha *)malloc(sizeof(NoPilha));
    if (novo == NULL) {
        printf("Erro de memoria ao arquivar cliente.\n");
        exit(1);
    }

    novo->cliente = cliente;
    novo->proximo = pilha->topo;
    pilha->topo = novo;
    pilha->tamanho++;
}

void liberarPilhaArquivados(PilhaArquivados *pilha) {
    NoPilha *atual = pilha->topo;

    while (atual != NULL) {
        NoPilha *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    pilha->topo = NULL;
    pilha->tamanho = 0;
}
