#include <stdio.h>

#include "fila_compradores.h"
#include "lista_espera.h"
#include "pilha_arquivados.h"
#include "sistema.h"
#include "utilitarios.h"

int main(void) {
    ListaEspera listaEspera;
    FilaCompradores filaCompradores;
    PilhaArquivados pilhaArquivados;
    int opcao;

    inicializarListaEspera(&listaEspera);
    inicializarFilaCompradores(&filaCompradores);
    inicializarPilhaArquivados(&pilhaArquivados);

    do {
        imprimirTitulo("Sistema de Controle de Captacao de Clientes");
        printf("1. Cadastrar cliente\n");
        printf("2. Realizar contato\n");
        printf("3. Relatorios\n");
        printf("4. Sair\n");
        printf("\n");

        opcao = lerInteiro("Escolha uma opcao: ");
        informarOpcaoEscolhida(opcao);

        switch (opcao) {
            case 1:
                cadastrarCliente(&listaEspera);
                break;
            case 2:
                realizarContato(&listaEspera, &filaCompradores, &pilhaArquivados);
                break;
            case 3:
                menuRelatorios(&listaEspera, &filaCompradores, &pilhaArquivados);
                break;
            case 4:
                printf("Encerrando o programa...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 4);

    liberarListaEspera(&listaEspera);
    liberarFilaCompradores(&filaCompradores);
    liberarPilhaArquivados(&pilhaArquivados);

    return 0;
}
