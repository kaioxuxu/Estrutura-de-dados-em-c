#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "listal.h"

NoLista *inicioLista    = NULL;
NoLista *fimLista       = NULL;
NoLista *aux            = NULL;
NoLista *anterior       = NULL;
NoLista *novoNo         = NULL;
NoLista *atual          = NULL;

void inicializarListaL() {
    inicioLista     = NULL;
    fimLista        = NULL;
    atual           = NULL;
    aux             = NULL;
    anterior        = NULL;
    novoNo          = NULL;
}

void liberarElemento(NoLista *elemento) {
    if (!elemento) return;
    liberarElemento(elemento->proximo);
    free(elemento);
}

void liberarListal() {
    if (inicioLista) {
        liberarElemento(inicioLista);
        inicioLista = fimLista = atual = NULL;
    }
}

NoLista *criarNo(char *nome, int registro) {
    NoLista *p = malloc(sizeof(NoLista));
    if (!p) {
        perror("Sem memória");
        exit(1);
    }
    strcpy(p->nome, nome);
    p->registro = registro;
    p->proximo = p->anterior = NULL;
    return p;
}

void adicionarNoInicio() {
    novoNo->proximo = inicioLista;
    if (inicioLista) inicioLista->anterior = novoNo;
    inicioLista = novoNo;
    if (!fimLista) fimLista = novoNo;
}

void adicionarNoMeio() {
    anterior = aux->anterior;
    anterior->proximo = novoNo;
    novoNo->anterior = anterior;
    novoNo->proximo = aux;
    aux->anterior = novoNo;
}

void adicionarNaLista(char *nome, int registro) {
    novoNo = criarNo(nome, registro);

    if (!inicioLista) {
        inicioLista = fimLista = novoNo;
        return;
    }

    if (strcmp(novoNo->nome, inicioLista->nome) < 0) {
        adicionarNoInicio();
        return;
    }

    aux = inicioLista;
    while (aux->proximo && strcmp(novoNo->nome, aux->proximo->nome) >= 0)
        aux = aux->proximo;

    if (!aux->proximo) {
        aux->proximo = novoNo;
        novoNo->anterior = aux;
        fimLista = novoNo;
    } else {
        adicionarNoMeio();
    }
}

static void excluirDoInicio() {
    aux = inicioLista;
    inicioLista = inicioLista->proximo;
    if (inicioLista) inicioLista->anterior = NULL;
    else fimLista = NULL;
    free(aux);
}

static void excluirDoMeio() {
    anterior = aux->anterior;
    NoLista *prox = aux->proximo;
    anterior->proximo = prox;
    prox->anterior = anterior;
    free(aux);
}

static void excluirDoFim() {
    aux = fimLista;
    if (aux == inicioLista) {
        free(aux);
        inicioLista = fimLista = NULL;
        return;
    }
    anterior = aux->anterior;
    anterior->proximo = NULL;
    fimLista = anterior;
    free(aux);
}

void removerDaLista(char *nome) {
    if (!inicioLista) return;

    aux = inicioLista;
    while (aux && strcmp(aux->nome, nome)) 
        aux = aux->proximo;

    if (!aux) return;

    if (aux == inicioLista) excluirDoInicio();
    else if (aux == fimLista) excluirDoFim();
    else excluirDoMeio();
}

void irParaPrimeiro() {
    atual = inicioLista;
}

void irParaUltimo() {
    atual = fimLista;
}

NoLista *obterNoAtual() {
    return atual;
}

bool avancar() {
    if (!atual || !atual->proximo) return false;
    atual = atual->proximo;
    return true;
}

bool retroceder() {
    if (!atual || !atual->anterior) return false;
    atual = atual->anterior;
    return true;
}
