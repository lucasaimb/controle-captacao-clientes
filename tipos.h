#ifndef TIPOS_H
#define TIPOS_H

typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

typedef struct {
    char nome[100];
    char telefone[20];
    char email[100];
    Data dataCaptacao;
} Cliente;

typedef struct {
    char nome[100];
    char telefone[20];
    char email[100];
    Data dataCaptacao;
    Data dataNascimento;
    char rua[120];
    char numero[20];
    char bairro[80];
    char cidade[80];
    char estado[40];
    char cep[20];
    char cpf[20];
} Comprador;

#endif
