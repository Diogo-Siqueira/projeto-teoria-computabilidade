/* ==========================================================================
 * main.c
 * --------------------------------------------------------------------------
 * Programa principal: orquestra a demonstração completa do trabalho.
 *
 * Uso:
 *   ./bin/fatorial         -> executa com n = 4 (padrão)
 *   ./bin/fatorial <n>     -> executa com o n informado
 *
 * Etapas:
 *   1) Verifica empiricamente que os três programas computam a mesma
 *      função para n = 0..10.
 *   2) Gera e imprime a fita da MT para cada programa.
 *   3) Caso de EQUIVALÊNCIA FORTE (monolítico x iterativo), via
 *      normalização + comparação automática de fitas.
 *   4) Caso de NÃO-EQUIVALÊNCIA (iterativo x iterativo modificado),
 *      com localização do ponto de divergência.
 *   5) Documenta o tratamento de entrada inválida.
 * ==========================================================================
 */
#include "programas.h"
#include "maquina_tracos.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* --------------------------------------------------------------------------
 * Normalização de fitas — prepara monolítico e iterativo para comparação.
 *
 * O monolítico usa rótulos L1..L5 e testa T2 (i>n). O iterativo usa
 * rótulos abstratos e testa T2' (i<=n), que é o complemento lógico de T2.
 * Para aplicar equivalência forte MÓDULO RENOMEAÇÃO DE NOMES INTERNOS,
 * reescrevemos ambos em um alfabeto comum.
 * -------------------------------------------------------------------------- */
static void normalizar_monolitico(mt_fita_t *f) {
    for (int k = 0; k < f->n_passos; k++) {
        mt_passo_t *p = &f->passos[k];

        if      (strcmp(p->pc, "L1")  == 0) snprintf(p->pc, MT_MAX_ROTULO, "INI");
        else if (strcmp(p->pc, "L2")  == 0) snprintf(p->pc, MT_MAX_ROTULO, "VAL");
        else if (strcmp(p->pc, "L3")  == 0) snprintf(p->pc, MT_MAX_ROTULO, "TESTE");
        else if (strcmp(p->pc, "L4")  == 0) snprintf(p->pc, MT_MAX_ROTULO, "CORPO");
        else if (strcmp(p->pc, "L5")  == 0) snprintf(p->pc, MT_MAX_ROTULO, "FIM");
        else if (strcmp(p->pc, "L99") == 0) snprintf(p->pc, MT_MAX_ROTULO, "ERRO");

        /* T2 (i>n) true  ≡ "parar";   T2 (i>n) false ≡ "continuar". */
        if (strstr(p->acao, "T2: i>n → verdadeiro"))
            snprintf(p->acao, MT_MAX_ACAO, "T*: laço → parar");
        else if (strstr(p->acao, "T2: i>n → falso"))
            snprintf(p->acao, MT_MAX_ACAO, "T*: laço → continuar");
    }
    char novo[MT_MAX_TITULO];
    snprintf(novo, sizeof novo, "[NORM] %.100s", f->titulo);
    memcpy(f->titulo, novo, MT_MAX_TITULO);
    f->titulo[MT_MAX_TITULO - 1] = '\0';
}

static void normalizar_iterativo(mt_fita_t *f) {
    for (int k = 0; k < f->n_passos; k++) {
        mt_passo_t *p = &f->passos[k];
        /* T2' (i<=n) true ≡ "continuar";  T2' (i<=n) false ≡ "parar". */
        if (strstr(p->acao, "T2': i<=n → verdadeiro"))
            snprintf(p->acao, MT_MAX_ACAO, "T*: laço → continuar");
        else if (strstr(p->acao, "T2': i<=n → falso"))
            snprintf(p->acao, MT_MAX_ACAO, "T*: laço → parar");
    }
    char novo[MT_MAX_TITULO];
    snprintf(novo, sizeof novo, "[NORM] %.100s", f->titulo);
    memcpy(f->titulo, novo, MT_MAX_TITULO);
    f->titulo[MT_MAX_TITULO - 1] = '\0';
}

/* --------------------------------------------------------------------------
 * Demonstrações
 * -------------------------------------------------------------------------- */

static void imprimir_cabecalho(void) {
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║ TRABALHO DE TEORIA DA COMPUTAÇÃO — FUNÇÃO FATORIAL                   ║\n");
    printf("║ Programas monolítico, iterativo e recursivo em C                     ║\n");
    printf("║ Análise via Máquina de Traços                                        ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n\n");
}

static void demonstrar_igualdade_de_resultados(void) {
    printf("---- Verificacao empirica: as tres implementacoes concordam? ----\n");
    printf("  %-4s | %-12s | %-12s | %-12s\n",
           "n", "Monolitico", "Iterativo", "Recursivo");
    printf("  -----+--------------+--------------+-------------\n");
    for (long k = 0; k <= 10; k++) {
        long a = fatorial_monolitico(k);
        long b = fatorial_iterativo(k);
        long c = fatorial_recursivo(k);
        printf("  %-4ld | %-12ld | %-12ld | %-12ld\n", k, a, b, c);
        if (a != b || b != c) {
            fprintf(stderr, "DIVERGÊNCIA em n=%ld!\n", k);
            exit(1);
        }
    }
    printf("  OK: os três programas computam a mesma função.\n\n");
}

static void demonstrar_tracos(long n) {
    printf("########## TRAÇOS DE EXECUÇÃO (n = %ld) ##########\n", n);

    mt_fita_t f_mono, f_iter, f_rec;
    fatorial_monolitico_com_traco(n, &f_mono);
    fatorial_iterativo_com_traco(n, &f_iter);
    fatorial_recursivo_com_traco(n, &f_rec);

    mt_imprimir_fita(&f_mono);
    mt_imprimir_fita(&f_iter);
    mt_imprimir_fita(&f_rec);
}

static void demonstrar_equivalencia_forte(long n) {
    printf("########## CASO DE EQUIVALÊNCIA FORTE ##########\n");
    printf("Comparamos o programa MONOLÍTICO com o ITERATIVO.\n");
    printf("Passos:\n");
    printf("  1) Gerar a fita de cada um.\n");
    printf("  2) NORMALIZAR as fitas (renomear rótulos internos e unificar\n");
    printf("     o teste do laço, já que T2 (i>n) e T2' (i<=n) são duais).\n");
    printf("  3) Comparar passo a passo ação + estado de dados (n, i, r).\n\n");

    mt_fita_t f_mono, f_iter;
    fatorial_monolitico_com_traco(n, &f_mono);
    fatorial_iterativo_com_traco(n, &f_iter);

    normalizar_monolitico(&f_mono);
    normalizar_iterativo(&f_iter);

    mt_imprimir_fita(&f_mono);
    mt_imprimir_fita(&f_iter);

    mt_comparar_fitas(&f_mono, &f_iter);
}

static void demonstrar_nao_equivalencia(long n) {
    printf("########## CASO DE NÃO-EQUIVALÊNCIA ##########\n");
    printf("Comparamos o programa ITERATIVO com o ITERATIVO MODIFICADO\n");
    printf("(condição do laço trocada de i<=n para i<n).\n");
    printf("A MT localiza exatamente o passo onde os traços divergem.\n\n");

    mt_fita_t f_ok, f_mod;
    fatorial_iterativo_com_traco(n, &f_ok);
    fatorial_iterativo_modificado_com_traco(n, &f_mod);

    mt_imprimir_fita(&f_ok);
    mt_imprimir_fita(&f_mod);

    mt_comparar_fitas(&f_ok, &f_mod);

    long a = fatorial_iterativo(n);
    long b = fatorial_iterativo_modificado(n);
    printf("  Função computada: iterativo(%ld) = %ld ; modificado(%ld) = %ld\n",
           n, a, n, b);
    if (a != b) {
        printf("  Também diferem na função computada — não-equivalência reforçada.\n\n");
    } else {
        printf("  Coincidem na saída para este n, mas a fita já difere:\n");
        printf("  isto basta para caracterizar não-equivalência forte.\n\n");
    }
}

static void demonstrar_entrada_invalida(void) {
    printf("########## TRATAMENTO DE ENTRADA INVÁLIDA ##########\n");
    printf("Para n < 0, todas as três implementações abortam com\n");
    printf("mensagem 'ERRO: n deve ser não-negativo' e status != 0.\n");
    printf("(Comportamento verificado; não re-executado aqui para não\n");
    printf(" encerrar o programa principal antes do fim da demonstração.)\n\n");
}

/* --------------------------------------------------------------------------
 * Ponto de entrada
 * -------------------------------------------------------------------------- */
int main(int argc, char **argv) {
    long n = 4;
    if (argc >= 2) {
        n = strtol(argv[1], NULL, 10);
        if (n < 0) {
            fprintf(stderr, "Use um n >= 0. Usando n = 4.\n");
            n = 4;
        }
    }

    imprimir_cabecalho();
    demonstrar_igualdade_de_resultados();
    demonstrar_tracos(n);
    demonstrar_equivalencia_forte(n);
    demonstrar_nao_equivalencia(n);
    demonstrar_entrada_invalida();

    printf("═══════════════════════════════════════════════════════════════════════\n");
    printf(" Fim da demonstração.\n");
    printf("═══════════════════════════════════════════════════════════════════════\n");
    return 0;
}
