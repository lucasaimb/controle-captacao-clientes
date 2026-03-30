#include "utilitarios.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void limparBufferEntrada(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void lerLinha(const char *prompt, char *destino, size_t tamanho) {
    printf("%s", prompt);
    if (fgets(destino, (int)tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return;
    }

    destino[strcspn(destino, "\n")] = '\0';
}

int lerInteiro(const char *prompt) {
    char buffer[BUFFER_INPUT];
    char *fim;
    long valor;

    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return 0;
        }

        valor = strtol(buffer, &fim, 10);
        if (fim != buffer && (*fim == '\n' || *fim == '\0')) {
            return (int)valor;
        }

        printf("Entrada invalida. Digite um numero inteiro.\n");
    }
}

void imprimirTitulo(const char *titulo) {
    printf("\n==================================================\n");
    printf("%s\n", titulo);
    printf("==================================================\n\n");
}

void imprimirSubtitulo(const char *subtitulo) {
    printf("\n-------------------- %s --------------------\n\n", subtitulo);
}

void imprimirSeparador(void) {
    printf("\n--------------------------------------------------\n\n");
}

void informarOpcaoEscolhida(int opcao) {
    printf("\n[Opcao escolhida: %d]\n", opcao);
    imprimirSeparador();
}

static int ehAnoBissexto(int ano) {
    return (ano % 400 == 0) || (ano % 4 == 0 && ano % 100 != 0);
}

static int diasNoMes(int mes, int ano) {
    const int diasPorMes[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (mes == 2 && ehAnoBissexto(ano)) {
        return 29;
    }
    return diasPorMes[mes - 1];
}

static int dataValida(Data data) {
    if (data.ano < 1900 || data.mes < 1 || data.mes > 12) {
        return 0;
    }

    if (data.dia < 1 || data.dia > diasNoMes(data.mes, data.ano)) {
        return 0;
    }

    return 1;
}

Data lerData(const char *descricao) {
    Data data;
    char prompt[BUFFER_INPUT];

    while (1) {
        snprintf(prompt, sizeof(prompt), "%s (dd/mm/aaaa): ", descricao);
        printf("%s", prompt);

        if (scanf("%d/%d/%d", &data.dia, &data.mes, &data.ano) == 3) {
            limparBufferEntrada();
            if (dataValida(data)) {
                return data;
            }
        } else {
            limparBufferEntrada();
        }

        printf("Data invalida. Tente novamente.\n");
    }
}

static time_t dataParaTimeT(Data data) {
    struct tm tmData;

    memset(&tmData, 0, sizeof(tmData));
    tmData.tm_mday = data.dia;
    tmData.tm_mon = data.mes - 1;
    tmData.tm_year = data.ano - 1900;
    tmData.tm_isdst = -1;

    return mktime(&tmData);
}

int compararDatas(Data a, Data b) {
    if (a.ano != b.ano) {
        return a.ano - b.ano;
    }
    if (a.mes != b.mes) {
        return a.mes - b.mes;
    }
    return a.dia - b.dia;
}

int diasDesde(Data data) {
    time_t agora = time(NULL);
    time_t instanteData = dataParaTimeT(data);
    double diferenca = difftime(agora, instanteData);

    if (diferenca < 0) {
        return 0;
    }

    return (int)(diferenca / (60 * 60 * 24));
}

void imprimirData(Data data) {
    printf("%02d/%02d/%04d", data.dia, data.mes, data.ano);
}

void imprimirClienteBase(const ClienteBase *cliente) {
    printf("Nome: %s\n", cliente->nome);
    printf("Telefone: %s\n", cliente->telefone);
    printf("Email: %s\n", cliente->email);
    printf("Data de captacao: ");
    imprimirData(cliente->dataCaptacao);
    printf("\n");
}

void imprimirComprador(const ClienteComprador *cliente) {
    imprimirClienteBase(&cliente->base);
    printf("Data de nascimento: ");
    imprimirData(cliente->dataNascimento);
    printf("\n");
    printf("CPF: %s\n", cliente->cpf);
    printf("Endereco: %s, %s, %s, %s - %s, CEP %s\n",
           cliente->endereco.rua,
           cliente->endereco.numero,
           cliente->endereco.bairro,
           cliente->endereco.cidade,
           cliente->endereco.estado,
           cliente->endereco.cep);
}

ClienteBase cadastrarClienteBase(void) {
    ClienteBase cliente;

    imprimirTitulo("Cadastro de Cliente");
    lerLinha("Nome: ", cliente.nome, sizeof(cliente.nome));
    lerLinha("Telefone: ", cliente.telefone, sizeof(cliente.telefone));
    lerLinha("Email: ", cliente.email, sizeof(cliente.email));
    cliente.dataCaptacao = lerData("Data de captacao");

    return cliente;
}

ClienteComprador coletarDadosComprador(ClienteBase base) {
    ClienteComprador comprador;

    comprador.base = base;

    imprimirSubtitulo("Dados adicionais do comprador");
    comprador.dataNascimento = lerData("Data de nascimento");
    lerLinha("Rua: ", comprador.endereco.rua, sizeof(comprador.endereco.rua));
    lerLinha("Numero: ", comprador.endereco.numero, sizeof(comprador.endereco.numero));
    lerLinha("Bairro: ", comprador.endereco.bairro, sizeof(comprador.endereco.bairro));
    lerLinha("Cidade: ", comprador.endereco.cidade, sizeof(comprador.endereco.cidade));
    lerLinha("Estado: ", comprador.endereco.estado, sizeof(comprador.endereco.estado));
    lerLinha("CEP: ", comprador.endereco.cep, sizeof(comprador.endereco.cep));
    lerLinha("CPF: ", comprador.cpf, sizeof(comprador.cpf));

    return comprador;
}
