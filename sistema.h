#ifndef SISTEMA_H
#define SISTEMA_H

#include "fila_compradores.h"
#include "lista_espera.h"
#include "pilha_arquivados.h"

void cadastrarCliente(ListaEspera *lista);
void menuRelatorios(const ListaEspera *lista,
                    const FilaCompradores *fila,
                    const PilhaArquivados *pilha);
void realizarContato(ListaEspera *lista,
                     FilaCompradores *fila,
                     PilhaArquivados *pilha);

#endif
