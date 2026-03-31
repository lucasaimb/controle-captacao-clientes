#ifndef PILHA_ARQUIVADOS_H
#define PILHA_ARQUIVADOS_H

#include "tipos.h"

typedef struct NoPilha {
    Cliente cliente;
    struct NoPilha *proximo;
} NoPilha;

typedef struct {
    NoPilha *topo;
    int tamanho;
} PilhaArquivados;

void inicializarPilhaArquivados(PilhaArquivados *pilha);
void empilharArquivado(PilhaArquivados *pilha, Cliente cliente);
void liberarPilhaArquivados(PilhaArquivados *pilha);

#endif
