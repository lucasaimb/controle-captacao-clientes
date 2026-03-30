#include "sistema.h"

#include <stdio.h>

#include "utilitarios.h"

void cadastrarCliente(ListaEspera *lista) {
    ClienteBase cliente = cadastrarClienteBase();
    inserirOrdenadoEspera(lista, cliente);
    printf("Cliente cadastrado com sucesso.\n");
    imprimirSeparador();
}

static void relatorioQuantidadeAguardando(const ListaEspera *lista) {
    imprimirSubtitulo("Quantidade de clientes aguardando contato");
    printf("Clientes aguardando contato: %d\n", lista->tamanho);
    imprimirSeparador();
}

static void relatorioListaAguardando(const ListaEspera *lista) {
    const NoEspera *atual = lista->inicio;
    int indice = 1;

    imprimirTitulo("Clientes aguardando contato");
    if (atual == NULL) {
        printf("Nenhum cliente aguardando contato.\n");
        return;
    }

    while (atual != NULL) {
        printf("[%d]\n", indice++);
        imprimirClienteBase(&atual->cliente);
        printf("Dias aguardando: %d\n", diasDesde(atual->cliente.dataCaptacao));
        imprimirSeparador();
        atual = atual->proximo;
    }
}

static void relatorioCompradores(const FilaCompradores *fila) {
    const NoFila *atual = fila->inicio;
    int indice = 1;

    imprimirTitulo("Fila de compradores");
    if (atual == NULL) {
        printf("Nenhum comprador registrado.\n");
        return;
    }

    while (atual != NULL) {
        printf("[%d]\n", indice++);
        imprimirComprador(&atual->cliente);
        imprimirSeparador();
        atual = atual->proximo;
    }
}

static void relatorioArquivados(const PilhaArquivados *pilha) {
    const NoPilha *atual = pilha->topo;
    int indice = 1;

    imprimirTitulo("Clientes arquivados");
    if (atual == NULL) {
        printf("Nenhum cliente arquivado.\n");
        return;
    }

    while (atual != NULL) {
        printf("[%d]\n", indice++);
        imprimirClienteBase(&atual->cliente);
        imprimirSeparador();
        atual = atual->proximo;
    }
}

void menuRelatorios(const ListaEspera *lista,
                    const FilaCompradores *fila,
                    const PilhaArquivados *pilha) {
    int opcao;

    do {
        imprimirTitulo("Relatorios");
        printf("1. Numero de clientes aguardando contato\n");
        printf("2. Listar clientes aguardando contato com dias desde a captacao\n");
        printf("3. Listar compradores\n");
        printf("4. Listar arquivados\n");
        printf("0. Voltar\n");
        printf("\n");

        opcao = lerInteiro("Escolha uma opcao: ");
        informarOpcaoEscolhida(opcao);

        switch (opcao) {
            case 1:
                relatorioQuantidadeAguardando(lista);
                break;
            case 2:
                relatorioListaAguardando(lista);
                break;
            case 3:
                relatorioCompradores(fila);
                break;
            case 4:
                relatorioArquivados(pilha);
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}

static void exibirClienteAtual(const NoEspera *atual) {
    imprimirTitulo("Cliente em atendimento");
    imprimirClienteBase(&atual->cliente);
    printf("Dias aguardando: %d\n", diasDesde(atual->cliente.dataCaptacao));
    imprimirSeparador();
}

static void finalizarAtendimento(ListaEspera *lista,
                                 FilaCompradores *fila,
                                 PilhaArquivados *pilha,
                                 NoEspera **atual) {
    int comprou;

    comprou = lerInteiro("O cliente comprou o produto? (1-Sim / 2-Nao): ");
    informarOpcaoEscolhida(comprou);

    if (comprou == 1) {
        ClienteComprador comprador = coletarDadosComprador((*atual)->cliente);
        enfileirarComprador(fila, comprador);
        *atual = removerNoEspera(lista, *atual);
        printf("Cliente movido para a fila de compradores.\n");
        imprimirSeparador();
    } else if (comprou == 2) {
        int destino = lerInteiro("Deseja arquivar ou excluir? (1-Arquivar / 2-Excluir): ");
        informarOpcaoEscolhida(destino);

        if (destino == 1) {
            empilharArquivado(pilha, (*atual)->cliente);
            *atual = removerNoEspera(lista, *atual);
            printf("Cliente arquivado com sucesso.\n");
            imprimirSeparador();
        } else if (destino == 2) {
            *atual = removerNoEspera(lista, *atual);
            printf("Cliente removido do sistema.\n");
            imprimirSeparador();
        } else {
            printf("Opcao invalida. Atendimento nao finalizado.\n");
        }
    } else {
        printf("Opcao invalida. Atendimento nao finalizado.\n");
    }
}

void realizarContato(ListaEspera *lista,
                     FilaCompradores *fila,
                     PilhaArquivados *pilha) {
    NoEspera *atual;
    int opcao;
    char nome[TAM_NOME];

    if (lista->inicio == NULL) {
        printf("Nao ha clientes aguardando contato.\n");
        return;
    }

    atual = lista->inicio;

    do {
        if (atual == NULL) {
            printf("Nao ha mais clientes aguardando contato.\n");
            return;
        }

        exibirClienteAtual(atual);

        printf("1. Exibir proximo cliente\n");
        printf("2. Exibir cliente anterior\n");
        printf("3. Buscar cliente por nome\n");
        printf("4. Finalizar atendimento\n");
        printf("0. Voltar ao menu principal\n");
        printf("\n");

        opcao = lerInteiro("Escolha uma opcao: ");
        informarOpcaoEscolhida(opcao);

        switch (opcao) {
            case 1:
                if (atual->proximo != NULL) {
                    atual = atual->proximo;
                } else {
                    printf("Este ja e o ultimo cliente da lista.\n");
                }
                break;
            case 2:
                if (atual->anterior != NULL) {
                    atual = atual->anterior;
                } else {
                    printf("Este ja e o primeiro cliente da lista.\n");
                }
                break;
            case 3: {
                NoEspera *encontrado;
                lerLinha("Nome exato do cliente: ", nome, sizeof(nome));
                encontrado = buscarClienteEspera(lista, nome);
                if (encontrado != NULL) {
                    atual = encontrado;
                } else {
                    printf("Cliente nao encontrado. Permanecendo no cliente atual.\n");
                }
                break;
            }
            case 4:
                finalizarAtendimento(lista, fila, pilha, &atual);
                if (lista->inicio == NULL) {
                    printf("Todos os clientes foram processados.\n");
                    return;
                }
                if (atual == NULL) {
                    atual = lista->inicio;
                }
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
}
