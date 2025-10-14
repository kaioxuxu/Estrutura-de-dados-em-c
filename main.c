#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "listad.h"
#include "arvore.h"
#include "listal.h"
#include "auxiliar.h"

#define OP_SAIR      0
#define OP_ADICIONAR 1
#define OP_ALTERAR   2
#define OP_EXCLUIR   3
#define OP_PROCURAR  4
#define OP_RELATORIO 5

void exibirMenu();
void adicionarCliente();
void alterarCliente();
void excluirCliente();
void procurarCliente();
void gerarRelatorio();

ListaDinamica listaClientes;
NoArv *arvoreClientes = NULL;

int main(void)
{
    int opcao = -1;

    inicializarLista(&listaClientes);      // conforme listad.h
    ABinicializar();        // conforme arvore.h
    inicializarListaL();                    // conforme listal.h (lista ligada)

    printf("=== SIMULADOR DE CADASTRO DE CLIENTES ===\n\n");

    while (opcao != OP_SAIR)
    {
        exibirMenu();
        if (scanf("%d", &opcao) != 1){
            limparEntrada();
            printf("Entrada inválida!\n");
            opcao = -1;
            continue;
        }
        limparEntrada();

        switch (opcao){
            case OP_ADICIONAR: adicionarCliente(); break;
            case OP_ALTERAR: alterarCliente(); break;
            case OP_EXCLUIR: excluirCliente(); break;
            case OP_PROCURAR: procurarCliente(); break;
            case OP_RELATORIO: gerarRelatorio(); break;
            case OP_SAIR: printf("Encerrando o programa...\n"); break;
            default: printf("Opção inválida!\n"); break;
        }

        if (opcao != OP_SAIR)
            pausar();
    }

    liberarLista(&listaClientes);    // libera lista dinâmica
    ABfinalizar(arvoreClientes);      // finaliza árvore
    liberarListal();                  // libera lista ligada

    return 0;
}

void exibirMenu(void)
{
    printf("\n=== MENU PRINCIPAL ===\n");
    printf("[1] Adicionar Cliente\n");
    printf("[2] Alterar Cliente\n");
    printf("[3] Excluir Cliente\n");
    printf("[4] Procurar Cliente\n");
    printf("[5] Relatório\n");
    printf("[0] Sair\n");
    printf("Escolha uma opção: ");
}

void adicionarCliente()
{
    char cpf[12];
    printf("\n=== ADICIONAR CLIENTE ===\n");
    lerCpf(cpf);

    if (arvoreClientes != NULL)
    {
        NoArv *encontrado = ABlocalizar(arvoreClientes, cpf);
        if (encontrado != NULL)
        {
            printf("CPF já cadastrado!\n");
            return;
        }
    }

    DadosCliente clienteNovo;
    printf("\nDigite os dados do cliente:\n");
    lerDados(&clienteNovo, cpf);

    int registro = adicionarClienteD(&listaClientes, clienteNovo);
    if (registro == -1)
    {
        printf("Erro ao adicionar cliente na lista dinâmica!\n");
        return;
    }

    NoArv *novoNo = novoNO_arv(cpf, registro);
    ABadicionar(&arvoreClientes, novoNo);

    adicionarNaLista(clienteNovo.nome, registro);

    printf("Cliente cadastrado com sucesso!\n");
}
void alterarCliente()
{
    char cpf[12];
    printf("\n=== ALTERAR CLIENTE ===\n");
    lerCpf(cpf);

    NoArv *noEncontrado = ABlocalizar(arvoreClientes, cpf);
    if (noEncontrado == NULL)
    {
        printf("CPF não cadastrado!\n");
        return;
    }

    DadosCliente clienteAtual = obterCliente(&listaClientes, noEncontrado->registro);

    printf("\nDados atuais do cliente:\n");
    mostrarDados(&clienteAtual);

    DadosCliente novosDados;
    printf("\nDigite os novos dados do cliente:\n");
    lerDados(&novosDados, cpf);

    if (atualizarCliente(&listaClientes, noEncontrado->registro, novosDados))
    {
        // Atualizar nome na lista ligada
        removerDaLista(clienteAtual.nome);
        adicionarNaLista(novosDados.nome, noEncontrado->registro);
        printf("Cliente atualizado com sucesso!\n");
    }
    else
    {
        printf("Erro ao atualizar cliente!\n");
    }
}

void excluirCliente()
{
    char cpf[12];
    printf("\n=== EXCLUIR CLIENTE ===\n");
    lerCpf(cpf);

    NoArv *noEncontrado = ABlocalizar(arvoreClientes, cpf);
    if (noEncontrado == NULL)
    {
        printf("CPF não cadastrado!\n");
        return;
    }

    DadosCliente clienteExcluir = obterCliente(&listaClientes, noEncontrado->registro);

    ABexcluir(cpf);
    removerDaLista(clienteExcluir.nome);

    // Remove da lista dinâmica - implementação simples: não reaproveita índice,
    // então pode deixar "vazio" ou implementar lógica de remoção com deslocamento.
    // Aqui vamos só marcar cpf como vazio para simplificar:
    listaClientes.itens[noEncontrado->registro].cpf[0] = '\0';

    printf("Cliente excluído com sucesso!\n");
}

void procurarCliente()
{
    char cpf[12];
    printf("\n=== PROCURAR CLIENTE ===\n");
    lerCpf(cpf);

    NoArv *noEncontrado = ABlocalizar(arvoreClientes, cpf);
    if (noEncontrado == NULL)
    {
        printf("CPF não cadastrado!\n");
        return;
    }

    DadosCliente cliente = obterCliente(&listaClientes, noEncontrado->registro);
    mostrarDados(&cliente);
}

void gerarRelatorio()
{
    printf("\n=== RELATÓRIO DE CLIENTES ===\n");
    if (inicioLista == NULL)
    {
        printf("Nenhum cliente cadastrado.\n");
        return;
    }

    irParaPrimeiro();
    do
    {
        NoLista *noAtual = obterNoAtual();
        if (noAtual == NULL) break;

        // Pega o cliente pelo registro que está guardado na lista ligada
        int registro = noAtual->registro;
        DadosCliente c = obterCliente(&listaClientes, registro);

        printf("-------------------------\n");
        mostrarDados(&c);
    } while (avancar());
}
