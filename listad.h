#ifndef LISTAD_H
#define LISTAD_H

#include <stdbool.h>

typedef struct {
    char cpf[12];
    char nome[100];
    char endereco[100];
    char telefone[20];
    char email[100];
} DadosCliente;

typedef struct {
    DadosCliente *itens;
    int tamanho;
    int capacidade;
} ListaDinamica;

void inicializarLista(ListaDinamica *lista);
int adicionarClienteD(ListaDinamica *lista, DadosCliente cliente);
DadosCliente obterCliente(ListaDinamica *lista, int indice);
bool atualizarCliente(ListaDinamica *lista, int indice, DadosCliente novosDados);
void liberarLista(ListaDinamica *lista);

#endif
