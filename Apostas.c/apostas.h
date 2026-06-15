#ifndef APOSTAS_H
#define APOSTAS_H

#include "jogos.h"

/* Máximo de jogos que um boletim pode ter */
#define MAX_APOSTAS_BOLETIM 5

/* Opções de resultado */
#define VITORIA_CASA 1
#define EMPATE      0
#define VITORIA_FORA 2

/* Estrutura de odds para um jogo */
typedef struct {
    float odd_casa;  /* Odd para vitória da casa (1) */
    float odd_empate;/* Odd para empate (X)           */
    float odd_fora;  /* Odd para vitória de fora (2)  */
} Odds;

/* Estrutura de uma aposta individual dentro do boletim */
typedef struct {
    int indice_jogo;   /* Qual o jogo (0 a 4) */
    int escolha;       /* 1=casa, 0=empate, 2=fora */
    float odd_escolha; /* Odd correspondente à escolha */
} ApostaJogo;

/* Estrutura do boletim completo */
typedef struct {
    char nome_utilizador[50]; /* Quem fez a aposta */
    ApostaJogo apostas[MAX_APOSTAS_BOLETIM];
    int num_apostas;          /* Quantos jogos apostou */
    float valor_apostado;     /* Dinheiro colocado */
    float ganho_potencial;    /* Valor * produto das odds */
    int jornada;              /* Jornada a que pertence */
    int validado;             /* 0=por validar, 1=ganhou, -1=perdeu */
} Boletim;

/* Vetor de odds para os jogos atuais */
extern Odds odds[NUM_JOGOS];

/* Gera odds aleatórias para os jogos da jornada */
void gerar_odds(void);

/* Mostra as odds dos jogos */
void mostrar_odds(void);

/* Cria um boletim de aposta para o utilizador */
void criar_boletim(const char *nome_utilizador, float *saldo);

/* Valida os boletins após os resultados e atualiza saldo */
void validar_boletins(const char *nome_utilizador, float *saldo);

#endif  