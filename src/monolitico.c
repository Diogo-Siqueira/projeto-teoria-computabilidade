/* ==========================================================================
 * monolitico.c
 * --------------------------------------------------------------------------
 * Programa MONOLÍTICO que computa a função fatorial.
 *
 * Função computada:
 *   f : N -> N
 *   f(0) = 1
 *   f(n) = 1 * 2 * ... * n, para n > 0
 *
 * Características monolíticas evidenciadas:
 *   - Fluxo de controle baseado em RÓTULOS e DESVIOS INCONDICIONAIS (goto).
 *   - Não há modularização: todo o fluxo está em uma única função linear.
 *   - Cada rótulo Lk corresponde a um ponto de controle (pc) observável
 *     pela Máquina de Traços.
 *
 * Correspondência rótulo <-> Máquina de Traços:
 *   L1  : INÍCIO     - teste de validade (T1: n < 0)
 *   L2  : INIT       - inicialização (O1: r:=1 ; O2: i:=1)
 *   L3  : TESTE      - teste do laço (T2: i > n)
 *   L4  : CORPO      - corpo do laço (O3: r:=r*i ; O4: i:=i+1)
 *   L5  : FIM        - retorno do resultado
 *   L99 : ERRO       - sinalização de entrada inválida
 *
 * Variáveis de estado: n, i, r.
 * Operações atômicas:  O1 (r:=1), O2 (i:=1), O3 (r:=r*i), O4 (i:=i+1).
 * Testes:              T1 (n<0), T2 (i>n).
 * ==========================================================================
 */
#include "programas.h"
#include <stdio.h>
#include <stdlib.h>

/* --------------------------------------------------------------------------
 * Versão pura — monolítica com goto real.
 *
 * Observação: goto explícitos são colocados também nos pontos onde haveria
 * fall-through natural. Isso é INTENCIONAL: deixa cada rótulo L1..L5
 * visivelmente em uso e reforça a natureza monolítica do fluxo.
 * -------------------------------------------------------------------------- */
long fatorial_monolitico(long n) {
    long i = 0, r = 0;

    goto L1;            /* desvio explícito para o primeiro rótulo */

L1: /* teste de validade da entrada — T1 */
    if (n < 0) goto L99;
    goto L2;

L2: /* inicialização — O1, O2 */
    r = 1;
    i = 1;
    goto L3;

L3: /* teste do laço — T2 */
    if (i > n) goto L5;
    goto L4;

L4: /* corpo — O3, O4 */
    r = r * i;
    i = i + 1;
    goto L3;

L5: /* fim */
    return r;

L99: /* erro */
    fprintf(stderr, "ERRO: n deve ser não-negativo. n = %ld\n", n);
    exit(1);
}

/* --------------------------------------------------------------------------
 * Versão instrumentada — mesma estrutura, alimenta a Máquina de Traços.
 * -------------------------------------------------------------------------- */
long fatorial_monolitico_com_traco(long n, mt_fita_t *fita) {
    long i = 0, r = 0;

    char titulo[128];
    snprintf(titulo, sizeof titulo, "MONOLÍTICO (C, goto) para n = %ld", n);
    mt_iniciar(fita, titulo);
    mt_registrar_inicio(fita, "L1", n);

    goto L1;

L1:
    if (n < 0) {
        mt_registrar_teste(fita, "T1: n<0 → verdadeiro", "L99",
                           n, i, r, 1, 0, 0);
        goto L99;
    } else {
        mt_registrar_teste(fita, "T1: n<0 → falso", "L2",
                           n, i, r, 1, 0, 0);
        goto L2;
    }

L2:
    r = 1;
    i = 1;
    mt_registrar_operacao(fita, "O1: r:=1 ; O2: i:=1", "L3",
                          n, i, r, 1, 1, 1);
    goto L3;

L3:
    if (i > n) {
        mt_registrar_teste(fita, "T2: i>n → verdadeiro", "L5",
                           n, i, r, 1, 1, 1);
        goto L5;
    } else {
        mt_registrar_teste(fita, "T2: i>n → falso", "L4",
                           n, i, r, 1, 1, 1);
        goto L4;
    }

L4:
    r = r * i;
    i = i + 1;
    mt_registrar_operacao(fita, "O3: r:=r*i ; O4: i:=i+1", "L3",
                          n, i, r, 1, 1, 1);
    goto L3;

L5:
    mt_registrar_fim(fita, r);
    return r;

L99:
    mt_registrar_erro(fita, "Entrada inválida: n < 0");
    fprintf(stderr, "ERRO: n < 0\n");
    exit(1);
}
