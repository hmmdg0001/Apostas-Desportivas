#ifndef EQUIPAS_H
#define EQUIPAS_H

/* Número total de equipas no sistema */
#define NUM_EQUIPAS 10

/* Tamanho máximo do nome de uma equipa */
#define TAM_NOME_EQUIPA 50

/* Vetor global com os nomes das equipas */
extern char equipas[NUM_EQUIPAS][TAM_NOME_EQUIPA];

/* Inicializa as equipas com nomes predefinidos */
void inicializar_equipas(void);

/* Mostra a lista de todas as equipas */
void listar_equipas(void);

#endif