#ifndef ARVORE_H
#define ARVORE_H

#include <stdlib.h>

typedef struct no_arv {
    char cpf[12];
    int registro;
    struct no_arv *dir;
    struct no_arv *esq;
} NoArv;

extern NoArv *ABinicio;
extern NoArv *ABanterior;

NoArv *novoNO_arv(char *cpf, int registro);
void  ABinicializar();
void ABadicionar(NoArv **raiz, NoArv *novo);
NoArv *ABlocalizar(NoArv *aonde, char *cpf);
void  ABexcluir(char *cpf);
void  ABprocurar(char *cpf);
void  ABfinalizar(NoArv *elemento);

#endif
