#ifndef UTILITARIOS_H
#define UTILITARIOS_H

#include <stddef.h>
#include "tipos.h"

void limparBufferEntrada(void);
void lerLinha(const char *prompt, char *destino, size_t tamanho);
int lerInteiro(const char *prompt);
void imprimirTitulo(const char *titulo);
void imprimirSubtitulo(const char *subtitulo);
void imprimirSeparador(void);
void informarOpcaoEscolhida(int opcao);
Data lerData(const char *descricao);
int compararDatas(Data a, Data b);
int diasDesde(Data data);
void imprimirData(Data data);
void imprimirClienteBase(const ClienteBase *cliente);
void imprimirComprador(const ClienteComprador *cliente);
ClienteBase cadastrarClienteBase(void);
ClienteComprador coletarDadosComprador(ClienteBase base);

#endif
