#include "fila_compradores.h"

#include <stdio.h>
#include <stdlib.h>

void inicializarFilaCompradores(FilaCompradores *fila) {
    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;
}

void enfileirarComprador(FilaCompradores *fila, ClienteComprador cliente) {
    NoFila *novo = (NoFila *)malloc(sizeof(NoFila));
    if (novo == NULL) {
        printf("Erro de memoria ao registrar comprador.\n");
        exit(1);
    }

    novo->cliente = cliente;
    novo->proximo = NULL;

    if (fila->fim == NULL) {
        fila->inicio = novo;
        fila->fim = novo;
    } else {
        fila->fim->proximo = novo;
        fila->fim = novo;
    }

    fila->tamanho++;
}

void liberarFilaCompradores(FilaCompradores *fila) {
    NoFila *atual = fila->inicio;

    while (atual != NULL) {
        NoFila *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    fila->inicio = NULL;
    fila->fim = NULL;
    fila->tamanho = 0;
}
