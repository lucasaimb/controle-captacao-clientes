#ifndef PILHA_ARQUIVADOS_H
#define PILHA_ARQUIVADOS_H

#include "tipos.h"

typedef struct NoPilha {
    ClienteBase cliente; // Aqui é como se fosse o "Dado" da pilha
    struct NoPilha *proximo; // O próximo nó da estrutura
} NoPilha;

typedef struct {
    NoPilha *topo; // Estrutura da pilha montada em si contem um No de pilha que representa o topo
    int tamanho; // E um tamanho da pilha
} PilhaArquivados;

void inicializarPilhaArquivados(PilhaArquivados *pilha);
void empilharArquivado(PilhaArquivados *pilha, ClienteBase cliente);
void liberarPilhaArquivados(PilhaArquivados *pilha);

#endif
