#ifndef AUXILIAR_H
#define AUXILIAR_H

#include "listad.h"
#include <stdbool.h>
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
void lerTexto(char *buffer, int tamanho, const char *msg);
void lerCpf(char *cpf);
bool cpfValido(const char *cpf);
void lerDados(DadosCliente *c, const char *cpf);
void mostrarDados(const DadosCliente *c);
void pausar();
void limparEntrada();

#endif // AUXILIAR_H
