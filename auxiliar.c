#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "auxiliar.h"

void lerTexto(char *buffer, int tamanho, const char *msg) {
    printf("%s", msg);
    if (fgets(buffer, tamanho, stdin)) {
        buffer[strcspn(buffer, "\n")] = 0;
    } else {
        buffer[0] = '\0';
    }
}

bool cpfValido(const char *cpf) {
    if (!cpf || strlen(cpf) != 11) return false;
    for (int i = 0; i < 11; i++) {
        if (!isdigit(cpf[i])) return false;
    }
    return true;
}

void lerCpf(char *cpf) {
    do {
        lerTexto(cpf, 12, "CPF (11 dígitos, apenas números): ");
        if (!cpfValido(cpf)) printf("CPF inválido!\n");
    } while (!cpfValido(cpf));
}

void lerDados(DadosCliente *c, const char *cpf) {
    limparEntrada();
    if (cpf) {
        strcpy(c->cpf, cpf);
    } else {
        lerCpf(c->cpf);
    }
    lerTexto(c->nome, sizeof(c->nome), "Nome: ");
    lerTexto(c->endereco, sizeof(c->endereco), "Endereço: ");
    lerTexto(c->telefone, sizeof(c->telefone), "Telefone: ");
    lerTexto(c->email, sizeof(c->email), "Email: ");
}

void mostrarDados(const DadosCliente *c) {
    printf("\n=== CLIENTE ===\n");
    printf("CPF: %s\n", c->cpf);
    printf("Nome: %s\n", c->nome);
    printf("Endereço: %s\n", c->endereco);
    printf("Telefone: %s\n", c->telefone);
    printf("Email: %s\n", c->email);
}

void pausar() {
    printf("\nPressione Enter...");
    getchar();
}

void limparEntrada() {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
}
