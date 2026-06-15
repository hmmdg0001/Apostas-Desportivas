#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "utilizadores.h"
#include "ficheiros.h"

/* Regista o utilizador, Devolve 1 se sucesso, 0 */
int registar_utilizador(void) {
    Utilizador novo;
    Utilizador lista[MAX_UTILIZADORES];
    int total, i;
    float saldo_inicial;

    printf("\n REGISTO DE UTILIZADOR \n");

    /* Pedir nome */
    printf("Nome: ");
    fgets(novo.nome, TAM_NOME, stdin);
    /* Remover newline do fgets */
    novo.nome[strcspn(novo.nome, "\n")] = '\0';

    /* Pedir email */
    printf("Email: ");
    fgets(novo.email, TAM_EMAIL, stdin);
    novo.email[strcspn(novo.email, "\n")] = '\0';

    /* Verificar se email já existe */
    total = carregar_utilizadores(lista, MAX_UTILIZADORES);
    for (i = 0; i < total; i++) {
        if (strcmp(lista[i].email, novo.email) == 0) {
            printf("Erro: este email ja esta registado!\n");
            return 0;
        }
    }

    /* Pedir password */
    printf("Password: ");
    fgets(novo.password, TAM_PASS, stdin);
    novo.password[strcspn(novo.password, "\n")] = '\0';

    /* Pedir saldo inicial */
    printf("Saldo inicial (euros): ");
    scanf("%f", &saldo_inicial);
    /* Limpar o buffer depois do scanf */
    while (getchar() != '\n');

    if (saldo_inicial < 0) {
        printf("Saldo nao pode ser negativo. A usar 0.\n");
        saldo_inicial = 0;
    }
    novo.saldo = saldo_inicial;

    /* Guardar no ficheiro */
    guardar_utilizador(&novo);

    printf("Utilizador registado com sucesso! Bem-vindo, %s!\n", novo.nome);
    return 1;
}

/* Faz login com email e password */
int login_utilizador(Utilizador *utilizador_logado) {
    char email[TAM_EMAIL];
    char password[TAM_PASS];
    Utilizador lista[MAX_UTILIZADORES];
    int total, i;

    printf("\n========== LOGIN ==========\n");
    printf("Email: ");
    fgets(email, TAM_EMAIL, stdin);
    email[strcspn(email, "\n")] = '\0';

    printf("Password: ");
    fgets(password, TAM_PASS, stdin);
    password[strcspn(password, "\n")] = '\0';

    /* Carregar utilizadores e comparar */
    total = carregar_utilizadores(lista, MAX_UTILIZADORES);
    for (i = 0; i < total; i++) {
        if (strcmp(lista[i].email, email) == 0 &&
            strcmp(lista[i].password, password) == 0) {
            /* Credenciais corretas: copiar para a estrutura */
            *utilizador_logado = lista[i];
            printf("Login efetuado com sucesso! Bem-vindo, %s!\n",
                   utilizador_logado->nome);
            return 1;
        }
    }

    printf("Email ou password incorretos!\n");
    return 0;
}

/* Atualiza o saldo de um utilizador no ficheiro */
void atualizar_saldo(const char *email, float novo_saldo) {
    Utilizador lista[MAX_UTILIZADORES];
    int total, i;
    FILE *fp;

    total = carregar_utilizadores(lista, MAX_UTILIZADORES);

    /* Encontrar o utilizador e atualizar o saldo */
    for (i = 0; i < total; i++) {
        if (strcmp(lista[i].email, email) == 0) {
            lista[i].saldo = novo_saldo;
            break;
        }
    }

    /* Reescrever o ficheiro completo */
    fp = fopen(FICHEIRO_UTILIZADORES, "w");
    if (fp == NULL) {
        printf("Erro ao atualizar saldo!\n");
        return;
    }

    for (i = 0; i < total; i++) {
        fprintf(fp, "%s|%s|%s|%.2f\n",
                lista[i].nome,
                lista[i].email,
                lista[i].password,
                lista[i].saldo);
    }
    fclose(fp);
}

/* Mostra o perfil do utilizador logado */
void mostrar_perfil(const Utilizador *u) {
    printf("\n MEU PERFIL \n");
    printf("  Nome  : %s\n", u->nome);
    printf("  Email : %s\n", u->email);
    printf("  Saldo : %.2f EUR\n", u->saldo);
}