#ifndef JOGOS_H
#define JOGOS_H

#include "equipas.h"

/* Número de jogos por jornada (10 equipas = 5 jogos) */
#define NUM_JOGOS 5

/* Estrutura que representa um jogo */
typedef struct {
    int equipa_casa;      /* Índice da equipa da casa */
    int equipa_fora;      /* Índice da equipa de fora */
    int resultado_casa;   /* Golos da equipa da casa (-1 se ainda não jogado) */
    int resultado_fora;   /* Golos da equipa de fora (-1 se ainda não jogado) */
    int jornada;          /* Número da jornada */
} Jogo;

/* Matriz de jogos da jornada atual */
extern Jogo jogos[NUM_JOGOS];

/* Número da jornada atual */
extern int jornada_atual;

/* Gera os 5 jogos da jornada aleatoriamente sem repetições */
void gerar_jogos(void);

/* Mostra os jogos da jornada atual com odds */
void mostrar_jogos(void);

/* Simula os resultados dos jogos aleatoriamente */
void simular_resultados(void);

/* Mostra os resultados depois de simulados */
void mostrar_resultados(void);

/* Guarda os jogos no ficheiro jogos.txt */
void guardar_jogos(void);

/* Carrega a jornada atual do ficheiro jogos.txt */
void carregar_jornada(void);

#endif