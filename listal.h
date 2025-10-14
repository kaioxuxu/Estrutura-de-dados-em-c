#ifndef LISTAL_H
#define LISTAL_H

#include <stdlib.h>
#include <stdbool.h>

typedef struct NoLista {
    char nome[101];
    int registro;
    struct NoLista *proximo;
    struct NoLista *anterior;
} NoLista;

extern NoLista *inicioLista;
extern NoLista *fimLista;
extern NoLista *aux;
extern NoLista *anterior;
extern NoLista *novoNo;
extern NoLista *atual;

void inicializarListaL();
void liberarListal();
void liberarElemento(NoLista *elemento);
NoLista *criarNo(char *nome, int registro);
void adicionarNaLista(char *nome, int registro);
void removerDaLista(char *nome);
void irParaPrimeiro();
void irParaUltimo();
NoLista *obterNoAtual();
bool avancar();
bool retroceder();

#endif
