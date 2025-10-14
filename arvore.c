#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "arvore.h"

NoArv *ABinicio = NULL;
NoArv *ABanterior = NULL;

void ABinicializar() {
    ABinicio = NULL;
}

void ABfinalizar(NoArv *elemento) {
    if (!elemento) return;
    ABfinalizar(elemento->esq);
    ABfinalizar(elemento->dir);
    free(elemento);
}

NoArv *novoNO_arv(char *cpf, int registro) {
    NoArv *p = malloc(sizeof(NoArv));
    if (!p) {
        printf("Erro de alocação de memória!\n");
        exit(1);
    }
    strcpy(p->cpf, cpf);
    p->registro = registro;
    p->esq = p->dir = NULL;
    return p;
}

void ABadicionar(NoArv **raiz, NoArv *novo) {
    if (*raiz == NULL) {
        *raiz = novo;
        return;
    }

    if (strcmp(novo->cpf, (*raiz)->cpf) > 0) {
        ABadicionar(&(*raiz)->dir, novo);
    } else {
        ABadicionar(&(*raiz)->esq, novo);
    }
}

NoArv *ABlocalizar(NoArv *aonde, char *cpf) {
    if (!aonde) return NULL;
    if (!strcmp(aonde->cpf, cpf)) return aonde;

    ABanterior = aonde;
    if (strcmp(cpf, aonde->cpf) > 0)
        return ABlocalizar(aonde->dir, cpf);
    return ABlocalizar(aonde->esq, cpf);
}

void ABprocurar(char *cpf) {
    NoArv *res = ABlocalizar(ABinicio, cpf);
    if (res)
        printf("CPF encontrado: %s | Registro: %d\n", res->cpf, res->registro);
    else
        printf("CPF não cadastrado.\n");
}

void ABexcluir(char *cpf) {
    if (!ABinicio) {
        printf("Árvore vazia.\n");
        return;
    }

    NoArv *aux = ABlocalizar(ABinicio, cpf);
    if (!aux) {
        printf("CPF não cadastrado.\n");
        return;
    }

    if (aux == ABinicio)
        ABinicio = NULL;
    else if (strcmp(aux->cpf, ABanterior->cpf) > 0)
        ABanterior->dir = NULL;
    else
        ABanterior->esq = NULL;

    if (aux->esq) ABadicionar(&ABinicio, aux->esq);
    if (aux->dir) ABadicionar(&ABinicio, aux->dir);
    free(aux);
}
