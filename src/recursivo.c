/* ==========================================================================
 * recursivo.c
 * --------------------------------------------------------------------------
 * Programa RECURSIVO que computa a função fatorial.
 *
 * Função computada:
 *   f(0) = 1                  (caso base)
 *   f(n) = n * f(n-1), n > 0  (passo recursivo)
 *
 * Características recursivas evidenciadas:
 *   - Presença EXPLÍCITA da CONDIÇÃO BASE de parada (n == 0).
 *   - PASSO RECURSIVO sobre instância menor (n - 1).
 *   - Terminação garantida por decrescimento estrito sobre N.
 *
 * Operações/testes:
 *   T1     : n < 0         (validação no wrapper)
 *   T_base : n == 0        (condição base)
 *   O_base : retorna 1
 *   O_rec  : retorna n * f(n-1)
 * ==========================================================================
 */
#include "programas.h"
#include <stdio.h>
#include <stdlib.h>

/* Núcleo recursivo puro. */
static long fat_rec(long n) {
    if (n == 0) return 1;         /* T_base → O_base  */
    return n * fat_rec(n - 1);    /* O_rec            */
}

long fatorial_recursivo(long n) {
    if (n < 0) {
        fprintf(stderr, "ERRO: n deve ser não-negativo. n = %ld\n", n);
        exit(1);
    }
    return fat_rec(n);
}

/* Núcleo recursivo instrumentado. */
static long fat_rec_traco(long n, int profundidade, mt_fita_t *fita) {
    char msg[MT_MAX_ACAO];

    snprintf(msg, sizeof msg, "CALL fat_rec(%ld)", n);
    mt_registrar_chamada(fita, msg, n, profundidade);

    if (n == 0) {
        mt_registrar_teste(fita, "T_base: n==0 → verdadeiro", "BASE",
                           n, 0, 0, 1, 0, 0);
        snprintf(msg, sizeof msg, "RET 1");
        mt_registrar_retorno(fita, msg, 1, profundidade);
        return 1;
    }
    mt_registrar_teste(fita, "T_base: n==0 → falso", "REC",
                       n, 0, 0, 1, 0, 0);

    long sub = fat_rec_traco(n - 1, profundidade + 1, fita);
    long res = n * sub;

    snprintf(msg, sizeof msg, "O_rec: %ld * %ld = %ld", n, sub, res);
    mt_registrar_operacao(fita, msg, "REC", n, 0, res, 1, 0, 1);
    snprintf(msg, sizeof msg, "RET %ld", res);
    mt_registrar_retorno(fita, msg, res, profundidade);

    return res;
}

long fatorial_recursivo_com_traco(long n, mt_fita_t *fita) {
    char titulo[128];
    snprintf(titulo, sizeof titulo, "RECURSIVO (C, pilha) para n = %ld", n);
    mt_iniciar(fita, titulo);
    mt_registrar_inicio(fita, "INI", n);

    if (n < 0) {
        mt_registrar_teste(fita, "T1: n<0 → verdadeiro", "ERRO",
                           n, 0, 0, 1, 0, 0);
        mt_registrar_erro(fita, "Entrada inválida: n < 0");
        fprintf(stderr, "ERRO: n < 0\n");
        exit(1);
    }
    mt_registrar_teste(fita, "T1: n<0 → falso", "REC",
                       n, 0, 0, 1, 0, 0);

    long r = fat_rec_traco(n, 0, fita);
    mt_registrar_fim(fita, r);
    return r;
}
