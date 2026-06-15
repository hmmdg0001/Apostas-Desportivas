#ifndef UTILIZADORES_H
#define UTILIZADORES_H

/* Tamanhos máximos dos campos */
#define TAM_NOME  50
#define TAM_EMAIL 100
#define TAM_PASS  50

/* Número máximo de utilizadores no sistema */
#define MAX_UTILIZADORES 50

/* Estrutura de um utilizador */
typedef struct {
    char nome[TAM_NOME];
    char email[TAM_EMAIL];
    char password[TAM_PASS];
    float saldo;
} Utilizador;

/* Regista um novo utilizador */
int registar_utilizador(void);

/* Faz login de um utilizador existente, devolve o índice ou -1 */
int login_utilizador(Utilizador *utilizador_logado);

/* Atualiza o saldo de um utilizador no ficheiro */
void atualizar_saldo(const char *email, float novo_saldo);

/* Mostra informações do utilizador atual */
void mostrar_perfil(const Utilizador *u);

#endif