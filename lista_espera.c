#include "lista_espera.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utilitarios.h"

void inicializarListaEspera(ListaEspera *lista) {
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}

static NoEspera *criarNoEspera(ClienteBase cliente) {
    NoEspera *novo = (NoEspera *)malloc(sizeof(NoEspera));
    if (novo == NULL) {
        printf("Erro de memoria ao cadastrar cliente.\n");
        exit(1);
    }

    novo->cliente = cliente;
    novo->anterior = NULL;
    novo->proximo = NULL;
    return novo;
}

void inserirOrdenadoEspera(ListaEspera *lista, ClienteBase cliente) {
    NoEspera *novo = criarNoEspera(cliente);
    NoEspera *atual = lista->inicio;

    if (lista->inicio == NULL) {
        lista->inicio = novo;
        lista->fim = novo;
        lista->tamanho++;
        return;
    }

    while (atual != NULL &&
           compararDatas(atual->cliente.dataCaptacao, cliente.dataCaptacao) <= 0) {
        atual = atual->proximo;
    }

    if (atual == lista->inicio) {
        novo->proximo = lista->inicio;
        lista->inicio->anterior = novo;
        lista->inicio = novo;
    } else if (atual == NULL) {
        novo->anterior = lista->fim;
        lista->fim->proximo = novo;
        lista->fim = novo;
    } else {
        novo->proximo = atual;
        novo->anterior = atual->anterior;
        atual->anterior->proximo = novo;
        atual->anterior = novo;
    }

    lista->tamanho++;
}

NoEspera *buscarClienteEspera(ListaEspera *lista, const char *nome) {
    NoEspera *atual = lista->inicio;

    while (atual != NULL) {
        if (strcmp(atual->cliente.nome, nome) == 0) {
            return atual;
        }
        atual = atual->proximo;
    }

    return NULL;
}

NoEspera *removerNoEspera(ListaEspera *lista, NoEspera *no) {
    NoEspera *proximoSugerido;

    if (no == NULL) {
        return NULL;
    }

    proximoSugerido = (no->proximo != NULL) ? no->proximo : no->anterior;

    if (no->anterior != NULL) {
        no->anterior->proximo = no->proximo;
    } else {
        lista->inicio = no->proximo;
    }

    if (no->proximo != NULL) {
        no->proximo->anterior = no->anterior;
    } else {
        lista->fim = no->anterior;
    }

    free(no);
    lista->tamanho--;

    return proximoSugerido;
}

void liberarListaEspera(ListaEspera *lista) {
    NoEspera *atual = lista->inicio;

    while (atual != NULL) {
        NoEspera *proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    lista->inicio = NULL;
    lista->fim = NULL;
    lista->tamanho = 0;
}
