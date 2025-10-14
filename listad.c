#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "listad.h"

#define CAPACIDADE_INICIAL 5
#define FATOR_EXPANSAO 2

void inicializarLista(ListaDinamica *lista) {
    if (!lista) return;
    lista->itens = malloc(CAPACIDADE_INICIAL * sizeof(DadosCliente));
    if (!lista->itens) {
        perror("Sem memória");
        exit(1);
    }
    lista->tamanho = 0;
    lista->capacidade = CAPACIDADE_INICIAL;
}

int adicionarClienteD(ListaDinamica *lista, DadosCliente cliente) {
    if (!lista) return -1;

    if (lista->tamanho == lista->capacidade) {
        int novaCapacidade = lista->capacidade * FATOR_EXPANSAO;
        DadosCliente *temp = realloc(lista->itens, novaCapacidade * sizeof(DadosCliente));
        if (!temp) return -1;
        lista->itens = temp;
        lista->capacidade = novaCapacidade;
    }

    lista->itens[lista->tamanho] = cliente;
    return lista->tamanho++;
}

DadosCliente obterCliente(ListaDinamica *lista, int indice) {
    DadosCliente clienteVazio = {0};
    if (!lista || indice < 0 || indice >= lista->tamanho) return clienteVazio;
    return lista->itens[indice];
}

bool atualizarCliente(ListaDinamica *lista, int indice, DadosCliente novosDados) {
    if (!lista || indice < 0 || indice >= lista->tamanho) return false;

    char cpfOriginal[12];
    strcpy(cpfOriginal, lista->itens[indice].cpf);
    lista->itens[indice] = novosDados;
    strcpy(lista->itens[indice].cpf, cpfOriginal);

    return true;
}

void liberarLista(ListaDinamica *lista) {
    if (!lista) return;
    if (lista->itens) free(lista->itens);
    lista->itens = NULL;
    lista->tamanho = 0;
    lista->capacidade = 0;
}
