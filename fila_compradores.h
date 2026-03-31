#ifndef FILA_COMPRADORES_H
#define FILA_COMPRADORES_H

#include "tipos.h"

typedef struct NoFila {
    Comprador cliente;
    struct NoFila *proximo;
} NoFila;

typedef struct {
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} FilaCompradores;

void inicializarFilaCompradores(FilaCompradores *fila);
void enfileirarComprador(FilaCompradores *fila, Comprador cliente);
void liberarFilaCompradores(FilaCompradores *fila);

#endif
