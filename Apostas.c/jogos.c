#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "jogos.h"
#include "apostas.h"
#include "ficheiros.h"

/* Variáveis globais do módulo */
Jogo jogos[NUM_JOGOS];
int jornada_atual = 1;

/* Gera 5 jogos aleatórios sem repetir equipas */
void gerar_jogos(void) {
    int i, j, pos1, pos2;
    int disponiveis[NUM_EQUIPAS];
    int temp;
    int n = NUM_EQUIPAS;

    /* Inicializar vetor de índices disponíveis */
    for (i = 0; i < NUM_EQUIPAS; i++) {
        disponiveis[i] = i;
    }

    /* Misturar o vetor (algoritmo Fisher-Yates) */
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = disponiveis[i];
        disponiveis[i] = disponiveis[j];
        disponiveis[j] = temp;
    }

    /* Emparelhar: equipa 0 vs 1, 2 vs 3, 4 vs 5, etc. */
    for (i = 0; i < NUM_JOGOS; i++) {
        jogos[i].equipa_casa    = disponiveis[i * 2];
        jogos[i].equipa_fora    = disponiveis[i * 2 + 1];
        jogos[i].resultado_casa = -1; /* Ainda não jogado */
        jogos[i].resultado_fora = -1;
        jogos[i].jornada        = jornada_atual;
    }

    printf("Jornada %d gerada com sucesso!\n", jornada_atual);
}

/* Mostra os jogos com as odds */
void mostrar_jogos(void) {
    int i;
    printf("\n========== JORNADA %d ==========\n", jornada_atual);
    printf("%-3s %-20s %-6s %-20s\n",
           "Nº", "Casa", "  vs", "Fora");
    for (i = 0; i < NUM_JOGOS; i++) {
        printf(" %d  %-20s  vs  %-20s\n",
               i + 1,
               equipas[jogos[i].equipa_casa],
               equipas[jogos[i].equipa_fora]);
        printf("     Odds: 1=%.2f  X=%.2f  2=%.2f\n",
               odds[i].odd_casa,
               odds[i].odd_empate,
               odds[i].odd_fora);
    }
}

/* Simula os resultados dos jogos com rand() */
void simular_resultados(void) {
    int i;
    printf("\n== A simular resultados da jornada %d... ==\n", jornada_atual);

    for (i = 0; i < NUM_JOGOS; i++) {
        jogos[i].resultado_casa = rand() % 5; /* 0 a 4 golos */
        jogos[i].resultado_fora = rand() % 5;
    }

    guardar_jogos();
    printf("Resultados simulados e guardados!\n");
}

/* Mostra os resultados finais dos jogos */
void mostrar_resultados(void) {
    int i;
    printf("\n========== RESULTADOS JORNADA %d ==========\n", jornada_atual);
    for (i = 0; i < NUM_JOGOS; i++) {
        if (jogos[i].resultado_casa == -1) {
            printf(" %d. %-15s vs %-15s  (Por jogar)\n",
                   i + 1,
                   equipas[jogos[i].equipa_casa],
                   equipas[jogos[i].equipa_fora]);
        } else {
            printf(" %d. %-15s %d - %d %-15s\n",
                   i + 1,
                   equipas[jogos[i].equipa_casa],
                   jogos[i].resultado_casa,
                   jogos[i].resultado_fora,
                   equipas[jogos[i].equipa_fora]);
        }
    }
    printf("============================================\n");
}

/* Guarda jogos da jornada no ficheiro jogos.txt
   Formato: jornada|casa|fora|res_casa|res_fora */
void guardar_jogos(void) {
    FILE *fp;
    int i;

    fp = fopen(FICHEIRO_JOGOS, "a");
    if (fp == NULL) {
        printf("Erro ao abrir %s para escrita!\n", FICHEIRO_JOGOS);
        return;
    }

    for (i = 0; i < NUM_JOGOS; i++) {
        fprintf(fp, "%d|%d|%d|%d|%d\n",
                jogos[i].jornada,
                jogos[i].equipa_casa,
                jogos[i].equipa_fora,
                jogos[i].resultado_casa,
                jogos[i].resultado_fora);
    }
    fclose(fp);
}

/* Carrega a última jornada do ficheiro jogos.txt */
void carregar_jornada(void) {
    FILE *fp;
    char linha[100];
    int j_num, casa, fora, r_casa, r_fora;
    int ultima_jornada = 0;
    int i = 0;

    fp = fopen(FICHEIRO_JOGOS, "r");
    if (fp == NULL) {
        return;
    }

    /* Descobrir o número da última jornada */
    while (fgets(linha, sizeof(linha), fp) != NULL) {
        if (sscanf(linha, "%d|%d|%d|%d|%d",
                   &j_num, &casa, &fora, &r_casa, &r_fora) == 5) {
            if (j_num > ultima_jornada) {
                ultima_jornada = j_num;
            }
        }
    }
    fclose(fp);

    if (ultima_jornada == 0) return;

    jornada_atual = ultima_jornada;

    /* Carregar os jogos dessa jornada */
    fp = fopen(FICHEIRO_JOGOS, "r");
    if (fp == NULL) return;

    i = 0;
    while (fgets(linha, sizeof(linha), fp) != NULL && i < NUM_JOGOS) {
        if (sscanf(linha, "%d|%d|%d|%d|%d",
                   &j_num, &casa, &fora, &r_casa, &r_fora) == 5) {
            if (j_num == ultima_jornada) {
                jogos[i].jornada        = j_num;
                jogos[i].equipa_casa    = casa;
                jogos[i].equipa_fora    = fora;
                jogos[i].resultado_casa = r_casa;
                jogos[i].resultado_fora = r_fora;
                i++;
            }
        }
    }
    fclose(fp);
}