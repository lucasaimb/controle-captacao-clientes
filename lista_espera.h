#ifndef LISTA_ESPERA_H
#define LISTA_ESPERA_H

#include "tipos.h"

typedef struct NoEspera {
    ClienteBase cliente; // A informação/dado que é guardado nesse caso é o Cliente
    struct NoEspera *anterior; // Seguinda a implementação de uma lista duplamente encadeada, o No da lista de espera tem referencia pro nó anterior
    struct NoEspera *proximo; // Aponta pro próximo como nas outras estruturas de Nós
} NoEspera;

typedef struct {
    NoEspera *inicio;
    NoEspera *fim;
    int tamanho;
} ListaEspera;

void inicializarListaEspera(ListaEspera *lista);
void inserirOrdenadoEspera(ListaEspera *lista, ClienteBase cliente);
NoEspera *buscarClienteEspera(ListaEspera *lista, const char *nome);
NoEspera *removerNoEspera(ListaEspera *lista, NoEspera *no);
void liberarListaEspera(ListaEspera *lista);

#endif
