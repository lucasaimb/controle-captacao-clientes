#ifndef FILA_COMPRADORES_H
#define FILA_COMPRADORES_H

#include "tipos.h"

typedef struct NoFila {
    ClienteComprador cliente;
    struct NoFila *proximo;
} NoFila;

typedef struct {
    NoFila *inicio;
    NoFila *fim;
    int tamanho;
} FilaCompradores;

void inicializarFilaCompradores(FilaCompradores *fila);
void enfileirarComprador(FilaCompradores *fila, ClienteComprador cliente);
void liberarFilaCompradores(FilaCompradores *fila);

#endif
