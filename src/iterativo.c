/* ==========================================================================
 * iterativo.c
 * --------------------------------------------------------------------------
 * Programa ITERATIVO que computa a função fatorial.
 *
 * Características iterativas evidenciadas:
 *   - Estrutura de REPETIÇÃO explícita (while).
 *   - Atualização EXPLÍCITA das variáveis de estado a cada iteração.
 *   - Invariante do laço: r = (i-1)!  e  1 <= i <= n+1.
 *
 * Operações: O1 (r:=1), O2 (i:=1), O3 (r:=r*i), O4 (i:=i+1).
 * Testes:    T1 (n<0), T2' (i<=n).
 * ==========================================================================
 */
#include "programas.h"
#include <stdio.h>
#include <stdlib.h>

long fatorial_iterativo(long n) {
    if (n < 0) {
        fprintf(stderr, "ERRO: n deve ser não-negativo. n = %ld\n", n);
        exit(1);
    }
    long r = 1;
    long i = 1;
    while (i <= n) {      /* T2' : continua enquanto i <= n */
        r = r * i;        /* O3 */
        i = i + 1;        /* O4 */
    }
    return r;
}

long fatorial_iterativo_com_traco(long n, mt_fita_t *fita) {
    char titulo[128];
    snprintf(titulo, sizeof titulo, "ITERATIVO (C, while) para n = %ld", n);
    mt_iniciar(fita, titulo);
    mt_registrar_inicio(fita, "INI", n);

    if (n < 0) {
        mt_registrar_teste(fita, "T1: n<0 → verdadeiro", "ERRO",
                           n, 0, 0, 1, 0, 0);
        mt_registrar_erro(fita, "Entrada inválida: n < 0");
        fprintf(stderr, "ERRO: n < 0\n");
        exit(1);
    }
    mt_registrar_teste(fita, "T1: n<0 → falso", "VAL",
                       n, 0, 0, 1, 0, 0);

    long r = 1;
    long i = 1;
    mt_registrar_operacao(fita, "O1: r:=1 ; O2: i:=1", "INIT",
                          n, i, r, 1, 1, 1);

    while (1) {
        if (i <= n) {
            mt_registrar_teste(fita, "T2': i<=n → verdadeiro", "CORPO",
                               n, i, r, 1, 1, 1);
        } else {
            mt_registrar_teste(fita, "T2': i<=n → falso", "FIM",
                               n, i, r, 1, 1, 1);
            break;
        }
        r = r * i;
        i = i + 1;
        mt_registrar_operacao(fita, "O3: r:=r*i ; O4: i:=i+1", "TESTE",
                              n, i, r, 1, 1, 1);
    }

    mt_registrar_fim(fita, r);
    return r;
}
