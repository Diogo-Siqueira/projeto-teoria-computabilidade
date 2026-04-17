/* ==========================================================================
 * iterativo_modificado.c
 * --------------------------------------------------------------------------
 * Programa ITERATIVO MODIFICADO (defeituoso de propósito).
 *
 * Esta tradução existe exclusivamente para demonstrar um caso de
 * NÃO-EQUIVALÊNCIA FORTE via Máquina de Traços.
 *
 * Modificação em relação a iterativo.c:
 *   - Teste do laço alterado de   T2' : i <= n
 *                       para      T2'': i <  n
 *
 * Consequência: para n >= 1, o resultado é (n-1)! em vez de n!.
 *
 * ATENÇÃO: este programa é incorreto por desígnio. NÃO use como
 * implementação de fatorial — é apenas peça didática.
 * ==========================================================================
 */
#include "programas.h"
#include <stdio.h>
#include <stdlib.h>

long fatorial_iterativo_modificado(long n) {
    if (n < 0) {
        fprintf(stderr, "ERRO: n deve ser não-negativo. n = %ld\n", n);
        exit(1);
    }
    long r = 1;
    long i = 1;
    /* DEFEITO INTENCIONAL: "i < n" em vez de "i <= n". */
    while (i < n) {
        r = r * i;
        i = i + 1;
    }
    return r;
}

long fatorial_iterativo_modificado_com_traco(long n, mt_fita_t *fita) {
    char titulo[128];
    snprintf(titulo, sizeof titulo,
             "ITERATIVO MODIFICADO (C, i<n) para n = %ld", n);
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
        if (i < n) {
            mt_registrar_teste(fita, "T2'': i<n → verdadeiro", "CORPO",
                               n, i, r, 1, 1, 1);
        } else {
            mt_registrar_teste(fita, "T2'': i<n → falso", "FIM",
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
