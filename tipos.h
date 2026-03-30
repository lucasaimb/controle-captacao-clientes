#ifndef TIPOS_H
#define TIPOS_H

#define TAM_NOME 100
#define TAM_TELEFONE 20
#define TAM_EMAIL 100
#define TAM_CPF 20
#define TAM_RUA 120
#define TAM_BAIRRO 80
#define TAM_CIDADE 80
#define TAM_ESTADO 40
#define TAM_CEP 20
#define BUFFER_INPUT 256

typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct {
    char rua[TAM_RUA];
    char numero[20];
    char bairro[TAM_BAIRRO];
    char cidade[TAM_CIDADE];
    char estado[TAM_ESTADO];
    char cep[TAM_CEP];
} Endereco;

typedef struct {
    char nome[TAM_NOME];
    char telefone[TAM_TELEFONE];
    char email[TAM_EMAIL];
    Data dataCaptacao;
} ClienteBase;

typedef struct {
    ClienteBase base;
    Data dataNascimento;
    Endereco endereco;
    char cpf[TAM_CPF];
} ClienteComprador;

#endif
