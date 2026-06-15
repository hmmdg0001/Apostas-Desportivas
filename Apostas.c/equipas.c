#include <stdio.h>
#include <string.h>
#include "equipas.h"

/* Vetor com os nomes das equipas */
char equipas[NUM_EQUIPAS][TAM_NOME_EQUIPA];

void inicializar_equipas(void) {
    strcpy(equipas[0], "Benfica");
    strcpy(equipas[1], "Porto");
    strcpy(equipas[2], "Sporting");
    strcpy(equipas[3], "Braga");
    strcpy(equipas[4], "Vitoria");
    strcpy(equipas[5], "Famalicao");
    strcpy(equipas[6], "Boavista");
    strcpy(equipas[7], "Aroes");
    strcpy(equipas[8], "Borba");
    strcpy(equipas[9], "Estoril");
}

/* Mostra a lista de todas as equipas no ecrã */
void listar_equipas(void) {
    int i;
    printf("\n Equipas Desportivas: \n");
    for (i = 0; i < NUM_EQUIPAS; i++) {
        printf("  %2d. %s\n", i + 1, equipas[i]);
    }
}