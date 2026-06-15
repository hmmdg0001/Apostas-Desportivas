#include "apostas.h"
#include "equipas.h"
#include "ficheiros.h"
#include "jogos.h"
#include "utilizadores.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* Protótipos das funções de menu */
void menu_principal(void);
void menu_utilizador(Utilizador *u);
void limpar_ecra(void);
void aguardar_enter(void);

/* Limpa o ecrã (funciona em Windows e Linux) */
void limpar_ecra(void) {
#ifdef _WIN32
  system("cls");
#else
  system("clear");
#endif
}

/* Pausa o programa até o utilizador carregar Enter */
void aguardar_enter(void) {
  printf("\nCarregue ENTER para continuar...");
  while (getchar() != '\n')
    ;
}

/*  Menu principal (antes do login) */
void menu_principal(void) {
  int opcao;
  Utilizador utilizador_logado;
  int logado = 0;

  do {
    limpar_ecra();
    printf("   Sistema de Apostas Desportivas\n");
    printf("  1. Registar conta\n");
    printf("  2. Fazer login\n");
    printf("  3. Ver equipas\n");
    printf("  0. Sair\n");
    printf("Opcao: ");
    scanf("%d", &opcao);
    while (getchar() != '\n')
      ;

    switch (opcao) {
    case 1:
      registar_utilizador();
      aguardar_enter();
      break;

    case 2:
      logado = login_utilizador(&utilizador_logado);
      if (logado) {
        menu_utilizador(&utilizador_logado);
      } else {
        aguardar_enter();
      }
      break;

    case 3:
      listar_equipas();
      aguardar_enter();
      break;

    case 0:
      printf("Ate logo!\n");
      break;

    default:
      printf("Opcao invalida!\n");
      aguardar_enter();
    }

  } while (opcao != 0);
}

/* Menu do utilizador autenticado */
void menu_utilizador(Utilizador *u) {
  int opcao;

  do {
    limpar_ecra();
    printf("  Bem-vindo, %s! | Saldo: %.2f EUR\n", u->nome, u->saldo);
    printf("  1. Ver jogos da jornada atual\n");
    printf("  2. Fazer aposta\n");
    printf("  3. Simular resultados\n");
    printf("  4. Ver resultados\n");
    printf("  5. Validar meus boletins\n");
    printf("  6. Nova jornada\n");
    printf("  7. Ver equipas\n");
    printf("  8. Ver meu perfil\n");
    printf("  0. Sair (logout)\n");
    printf("Opcao: ");
    scanf("%d", &opcao);
    while (getchar() != '\n')
      ;

    switch (opcao) {
    case 1:
      mostrar_jogos();
      aguardar_enter();
      break;

    case 2:
      /* Verificar se há jogos gerados */
      if (jogos[0].equipa_casa == jogos[0].equipa_fora &&
          jogos[0].equipa_casa == 0) {
        printf("Nao ha jogos gerados. Use opcao 6 para nova jornada.\n");
      } else if (jogos[0].resultado_casa != -1) {
        printf(
            "Os resultados ja foram simulados! Aguarde a proxima jornada.\n");
      } else {
        criar_boletim(u->nome, &u->saldo);
      }
      aguardar_enter();
      break;

    case 3:
      simular_resultados();
      mostrar_resultados();
      aguardar_enter();
      break;

    case 4:
      mostrar_resultados();
      aguardar_enter();
      break;

    case 5:
      validar_boletins(u->nome, &u->saldo);
      aguardar_enter();
      break;

    case 6:
      /* Avança para a próxima jornada */
      jornada_atual++;
      gerar_jogos();
      gerar_odds();
      mostrar_jogos();
      aguardar_enter();
      break;

    case 7:
      listar_equipas();
      aguardar_enter();
      break;

    case 8:
      mostrar_perfil(u);
      aguardar_enter();
      break;

    case 0:
      printf("Logout efetuado. Ate logo, %s!\n", u->nome);
      aguardar_enter();
      break;

    default:
      printf("Opcao invalida!\n");
      aguardar_enter();
    }

  } while (opcao != 0);
}

/* Função principal */
int main(void) {
  /* Inicializa seed aleatória com o tempo atual */
  srand((unsigned int)time(NULL));

  /* Inicializar as equipas */
  inicializar_equipas();

  /* Tentar carregar jornada existente do ficheiro */
  carregar_jornada();

  /* Se não houver jornada carregada, gerar a primeira */
  if (jornada_atual == 1 && jogos[0].equipa_casa == 0 &&
      jogos[0].equipa_fora == 0) {
    gerar_jogos();
    gerar_odds();
    printf("Primeira jornada gerada automaticamente!\n");
  }

  /* Entrar no menu principal */
  menu_principal();

  return 0;
}