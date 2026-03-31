#ifndef LISTA_ESPERA_H
#define LISTA_ESPERA_H

#include "tipos.h"

typedef struct NoEspera {
    Cliente cliente;
    struct NoEspera *anterior;
    struct NoEspera *proximo;
} NoEspera;

typedef struct {
    NoEspera *inicio;
    NoEspera *fim;
    int tamanho;
} ListaEspera;

void inicializarListaEspera(ListaEspera *lista);
void inserirOrdenadoEspera(ListaEspera *lista, Cliente cliente);
NoEspera *buscarClienteEspera(ListaEspera *lista, const char *nome);
NoEspera *removerNoEspera(ListaEspera *lista, NoEspera *no);
void liberarListaEspera(ListaEspera *lista);

#endif
