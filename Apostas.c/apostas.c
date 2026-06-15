#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "apostas.h"
#include "ficheiros.h"
#include "utilizadores.h"

/* Vetor global das odds */
Odds odds[NUM_JOGOS];

/* Gera odds aleatorias*/
void gerar_odds(void) {
    int i;
    /* rand() % 381 dá 0..380, dividir por 100 dá 0.00..3.80, somar 1.20 = 1.20..5.00 */
    for (i = 0; i < NUM_JOGOS; i++) {
        odds[i].odd_casa   = 1.20f + (rand() % 381) / 100.0f;
        odds[i].odd_empate = 1.20f + (rand() % 381) / 100.0f;
        odds[i].odd_fora   = 1.20f + (rand() % 381) / 100.0f;
    }
}

/* Odds dos jogos atuais*/
void mostrar_odds(void) {
    int i;
    printf("\n ODDS DA JORNADA %d \n", jornada_atual);
    for (i = 0; i < NUM_JOGOS; i++) {
        printf("Jogo %d: %-15s vs %-15s\n",
               i + 1,
               equipas[jogos[i].equipa_casa],
               equipas[jogos[i].equipa_fora]);
        printf("   1 (Casa): %.2f  |  X (Empate): %.2f  |  2 (Fora): %.2f\n",
               odds[i].odd_casa,
               odds[i].odd_empate,
               odds[i].odd_fora);
    }
}

/* Boletim de aposta */
void criar_boletim(const char *nome_utilizador, float *saldo) {
    Boletim b;
    int i, jogo_escolhido, resultado_escolhido;
    float produto_odds = 1.0f;
    int ja_apostado[NUM_JOGOS];

    /* Inicializar boletim */
    strncpy(b.nome_utilizador, nome_utilizador, 49);
    b.num_apostas = 0;
    b.jornada = jornada_atual;
    b.validado = 0;

    /* Marca todos os jogos como não apostados */
    for (i = 0; i < NUM_JOGOS; i++) {
        ja_apostado[i] = 0;
    }

    printf("\n CRIAR BOLETIM \n");
    printf("Saldo atual: %.2f EUR\n", *saldo);
    printf("Pode apostar em 1 a %d jogos.\n", NUM_JOGOS);

    mostrar_odds();

    /* Loop seleção de jogos */
    while (b.num_apostas < NUM_JOGOS) {
        printf("\nJogo a adicionar (1-%d) ou 0 para terminar: ", NUM_JOGOS);
        scanf("%d", &jogo_escolhido);
        while (getchar() != '\n');

        if (jogo_escolhido == 0) {
            if (b.num_apostas == 0) {
                printf("Tem de selecionar pelo menos um jogo!\n");
                continue;
            }
            break;
        }

        /* Valida o número do jogo */
        if (jogo_escolhido < 1 || jogo_escolhido > NUM_JOGOS) {
            printf("Jogo invalido! Escolha entre 1 e %d.\n", NUM_JOGOS);
            continue;
        }

        if (ja_apostado[jogo_escolhido - 1]) {
            printf("Ja apostou neste jogo!\n");
            continue;
        }

        printf("Resultado: 1 (Casa), 0 (Empate/X), 2 (Fora): ");
        scanf("%d", &resultado_escolhido);
        while (getchar() != '\n');

        if (resultado_escolhido != 1 &&
            resultado_escolhido != 0 &&
            resultado_escolhido != 2) {
            printf("Opcao invalida! Use 1, 0 ou 2.\n");
            continue;
        }

        /* Guardar a aposta no boletim */
        b.apostas[b.num_apostas].indice_jogo = jogo_escolhido - 1;
        b.apostas[b.num_apostas].escolha     = resultado_escolhido;

        /* Selecionar a odd correta */
        if (resultado_escolhido == 1) {
            b.apostas[b.num_apostas].odd_escolha =
                odds[jogo_escolhido - 1].odd_casa;
        } else if (resultado_escolhido == 0) {
            b.apostas[b.num_apostas].odd_escolha =
                odds[jogo_escolhido - 1].odd_empate;
        } else {
            b.apostas[b.num_apostas].odd_escolha =
                odds[jogo_escolhido - 1].odd_fora;
        }

        produto_odds *= b.apostas[b.num_apostas].odd_escolha;
        ja_apostado[jogo_escolhido - 1] = 1;
        b.num_apostas++;

        printf("Jogo adicionado! Odd acumulada: %.2f\n", produto_odds);
    }

    /* Pedir valor a apostar */
    printf("\nOdd total acumulada: %.2f\n", produto_odds);
    printf("Valor a apostar (maximo %.2f EUR): ", *saldo);
    scanf("%f", &b.valor_apostado);
    while (getchar() != '\n');

    /* Validar o valor */
    if (b.valor_apostado <= 0) {
        printf("Valor invalido!\n");
        return;
    }
    if (b.valor_apostado > *saldo) {
        printf("Saldo insuficiente! Tem apenas %.2f EUR.\n", *saldo);
        return;
    }

    /* Calcular ganho potencial */
    b.ganho_potencial = b.valor_apostado * produto_odds;

    /* Descontar do saldo */
    *saldo -= b.valor_apostado;
    atualizar_saldo(nome_utilizador, *saldo);  /* usa o email mas aqui passamos o nome */

    printf("\n--- RESUMO DO BOLETIM ---\n");
    printf("Valor apostado : %.2f EUR\n", b.valor_apostado);
    printf("Ganho potencial: %.2f EUR\n", b.ganho_potencial);
    printf("Saldo restante : %.2f EUR\n", *saldo);

    /* Guardar no ficheiro */
    guardar_boletim(&b);
}

/* Valida os boletins do utilizador e atualiza o saldo */
void validar_boletins(const char *nome_utilizador, float *saldo) {
    Boletim lista[100];
    int total, i, j;
    int resultado_correto;
    int acertou_tudo;
    int resultado_real;

    total = carregar_boletins(nome_utilizador, lista, 100);

    if (total == 0) {
        printf("Nao tem boletins para validar.\n");
        return;
    }

    printf("\n========== VALIDACAO DE BOLETINS ==========\n");

    for (i = 0; i < total; i++) {
        /* Só validar boletins desta jornada ainda por validar */
        if (lista[i].validado != 0 ||
            lista[i].jornada != jornada_atual) {
            continue;
        }

        /* Verificar se os resultados dos jogos estão disponíveis */
        if (jogos[0].resultado_casa == -1) {
            printf("Os resultados ainda nao foram simulados!\n");
            return;
        }

        acertou_tudo = 1; /* Assume que acertou até provar o contrário */

        for (j = 0; j < lista[i].num_apostas; j++) {
            int idx = lista[i].apostas[j].indice_jogo;
            int r_casa = jogos[idx].resultado_casa;
            int r_fora = jogos[idx].resultado_fora;

            /* Determinar resultado real: 1=casa, 0=empate, 2=fora */
            if (r_casa > r_fora) {
                resultado_real = 1;
            } else if (r_casa == r_fora) {
                resultado_real = 0;
            } else {
                resultado_real = 2;
            }

            if (lista[i].apostas[j].escolha != resultado_real) {
                acertou_tudo = 0;
                break;
            }
        }

        if (acertou_tudo) {
            lista[i].validado = 1;
            *saldo += lista[i].ganho_potencial;
            printf("Boletim %d: GANHOU! +%.2f EUR\n",
                   i + 1, lista[i].ganho_potencial);
        } else {
            lista[i].validado = -1;
            printf("Boletim %d: PERDEU. Melhor sorte na proxima!\n", i + 1);
        }

        atualizar_boletim_validado(&lista[i], i);
    }

    printf("Saldo atual: %.2f EUR\n", *saldo);
    atualizar_saldo(nome_utilizador, *saldo);
}