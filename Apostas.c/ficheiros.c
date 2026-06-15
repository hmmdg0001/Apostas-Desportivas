#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "ficheiros.h"

/* -----------------------------------------------
   Guarda um utilizador no ficheiro utilizadores.txt
   Formato: nome|email|password|saldo
   ----------------------------------------------- */
void guardar_utilizador(const Utilizador *u) {
    FILE *fp;

    fp = fopen(FICHEIRO_UTILIZADORES, "a");
    if (fp == NULL) {
        printf("Erro: nao foi possivel abrir %s para escrita!\n",
               FICHEIRO_UTILIZADORES);
        return;
    }

    fprintf(fp, "%s|%s|%s|%.2f\n",
            u->nome, u->email, u->password, u->saldo);

    fclose(fp);
}

/* -----------------------------------------------
   Carrega utilizadores do ficheiro
   Devolve o número de utilizadores carregados
   ----------------------------------------------- */
int carregar_utilizadores(Utilizador lista[], int max) {
    FILE *fp;
    int count = 0;
    char linha[256];

    fp = fopen(FICHEIRO_UTILIZADORES, "r");
    if (fp == NULL) {
        /* Ficheiro ainda não existe, está OK */
        return 0;
    }

    while (fgets(linha, sizeof(linha), fp) != NULL && count < max) {
        /* Remover newline */
        linha[strcspn(linha, "\n")] = '\0';

        /* Ignorar linhas vazias */
        if (strlen(linha) == 0) continue;

        /* Separar os campos pelo | */
        sscanf(linha, "%49[^|]|%99[^|]|%49[^|]|%f",
               lista[count].nome,
               lista[count].email,
               lista[count].password,
               &lista[count].saldo);
        count++;
    }

    fclose(fp);
    return count;
}

/* -----------------------------------------------
   Guarda um boletim de aposta no ficheiro
   Formato: nome|jornada|validado|valor|ganho|n|jogo,escolha,odd|...
   ----------------------------------------------- */
void guardar_boletim(const Boletim *b) {
    FILE *fp;
    char nome_ficheiro[100];
    int i;

    /* Nome do ficheiro: boletins_NomeUtilizador.txt */
    snprintf(nome_ficheiro, sizeof(nome_ficheiro),
             "boletins_%s.txt", b->nome_utilizador);

    fp = fopen(nome_ficheiro, "a");
    if (fp == NULL) {
        printf("Erro ao guardar boletim!\n");
        return;
    }

    /* Linha com dados gerais do boletim */
    fprintf(fp, "%s|%d|%d|%.2f|%.2f|%d",
            b->nome_utilizador,
            b->jornada,
            b->validado,
            b->valor_apostado,
            b->ganho_potencial,
            b->num_apostas);

    /* Dados de cada aposta individual */
    for (i = 0; i < b->num_apostas; i++) {
        fprintf(fp, "|%d,%d,%.2f",
                b->apostas[i].indice_jogo,
                b->apostas[i].escolha,
                b->apostas[i].odd_escolha);
    }
    fprintf(fp, "\n");

    fclose(fp);
    printf("Boletim guardado em %s\n", nome_ficheiro);
}

/* Carrega boletins de um utilizador do ficheiro
   Devolve o número de boletins carregados */
int carregar_boletins(const char *nome_utilizador, Boletim lista[], int max) {
    FILE *fp;
    char nome_ficheiro[100];
    char linha[512];
    int count = 0;
    int i, n;
    char *token;
    char temp[50];

    snprintf(nome_ficheiro, sizeof(nome_ficheiro),
             "boletins_%s.txt", nome_utilizador);

    fp = fopen(nome_ficheiro, "r");
    if (fp == NULL) {
        return 0;
    }

    while (fgets(linha, sizeof(linha), fp) != NULL && count < max) {
    linha[strcspn(linha, "\n")] = '\0'; 
    
    if (strlen(linha) == 0) continue;

        /* Ler campos principais */
        token = strtok(linha, "|");
        if (token == NULL) continue;
        strncpy(lista[count].nome_utilizador, token, 49);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        lista[count].jornada = atoi(token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        lista[count].validado = atoi(token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        lista[count].valor_apostado = (float)atof(token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        lista[count].ganho_potencial = (float)atof(token);

        token = strtok(NULL, "|");
        if (token == NULL) continue;
        n = atoi(token);
        lista[count].num_apostas = n;

        /* Ler cada aposta individual */
        for (i = 0; i < n; i++) {
            token = strtok(NULL, "|");
            if (token == NULL) break;
            sscanf(token, "%d,%d,%f",
                   &lista[count].apostas[i].indice_jogo,
                   &lista[count].apostas[i].escolha,
                   &lista[count].apostas[i].odd_escolha);
        }

        count++;
    }

    fclose(fp);
    return count;
}

/* Reescreve o ficheiro de boletins após validação */
void atualizar_boletim_validado(const Boletim *b, int indice) {
    /* Recarrega todos os jogos, atualiza e reescreve */
    Boletim lista[100];
    int total, i, j;
    FILE *fp;
    char nome_ficheiro[100];

    snprintf(nome_ficheiro, sizeof(nome_ficheiro),
             "boletins_%s.txt", b->nome_utilizador);

    total = carregar_boletins(b->nome_utilizador, lista, 100);

    if (indice >= 0 && indice < total) {
        lista[indice].validado = b->validado;
    }

    /* Reescrever o ficheiro */
    fp = fopen(nome_ficheiro, "w");
    if (fp == NULL) {
        printf("Erro ao atualizar boletim!\n");
        return; 
    }

    for (i = 0; i < total; i++) {
        fprintf(fp, "%s|%d|%d|%.2f|%.2f|%d",
                lista[i].nome_utilizador,
                lista[i].jornada,
                lista[i].validado,
                lista[i].valor_apostado,
                lista[i].ganho_potencial,
                lista[i].num_apostas);
        for (j = 0; j < lista[i].num_apostas; j++) {
            fprintf(fp, "|%d,%d,%.2f",
                    lista[i].apostas[j].indice_jogo,
                    lista[i].apostas[j].escolha,
                    lista[i].apostas[j].odd_escolha);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
}