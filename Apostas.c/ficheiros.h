#ifndef FICHEIROS_H
#define FICHEIROS_H

#include "utilizadores.h"
#include "apostas.h"

/* Nomes dos ficheiros usados pelo sistema */
#define FICHEIRO_UTILIZADORES "utilizadores.txt"
#define FICHEIRO_JOGOS        "jogos.txt"

/* Guarda um utilizador no ficheiro */
void guardar_utilizador(const Utilizador *u);

/* Carrega todos os utilizadores do ficheiro, devolve quantos carregou */
int carregar_utilizadores(Utilizador lista[], int max);

/* Guarda um boletim no ficheiro do utilizador */
void guardar_boletim(const Boletim *b);

/* Carrega boletins de um utilizador para validação */
int carregar_boletins(const char *nome_utilizador, Boletim lista[], int max);

/* Atualiza um boletim já validado no ficheiro */
void atualizar_boletim_validado(const Boletim *b, int indice_linha);

#endif