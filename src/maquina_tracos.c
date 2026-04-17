/* ==========================================================================
 * maquina_tracos.c
 * --------------------------------------------------------------------------
 * Implementação do módulo Máquina de Traços.
 * ==========================================================================
 */
#include "maquina_tracos.h"

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/* --------------------------------------------------------------------------
 * Inicialização e registro de passos
 * -------------------------------------------------------------------------- */

void mt_iniciar(mt_fita_t *f, const char *titulo) {
    f->n_passos  = 0;
    f->resultado = 0;
    f->terminou  = 0;
    strncpy(f->titulo, titulo, MT_MAX_TITULO - 1);
    f->titulo[MT_MAX_TITULO - 1] = '\0';
}

static mt_passo_t *mt__novo_passo(mt_fita_t *f) {
    if (f->n_passos >= MT_MAX_PASSOS) {
        fprintf(stderr, "[MT] ERRO: limite de passos (%d) excedido.\n",
                MT_MAX_PASSOS);
        exit(1);
    }
    mt_passo_t *p = &f->passos[f->n_passos];
    p->numero       = f->n_passos;
    p->profundidade = 0;
    p->n = p->i = p->r = 0;
    p->n_valido = p->i_valido = p->r_valido = 0;
    p->acao[0] = '\0';
    p->pc[0]   = '\0';
    f->n_passos++;
    return p;
}

void mt_registrar_inicio(mt_fita_t *f, const char *pc, long n) {
    mt_passo_t *p = mt__novo_passo(f);
    p->tipo = MT_INICIO;
    strncpy(p->acao, "INÍCIO", MT_MAX_ACAO - 1);
    strncpy(p->pc,   pc,       MT_MAX_ROTULO - 1);
    p->n = n;         p->n_valido = 1;
    p->i = 0;         p->i_valido = 0;
    p->r = 0;         p->r_valido = 0;
}

void mt_registrar_operacao(mt_fita_t *f, const char *acao, const char *pc,
                            long n, long i, long r,
                            int n_valido, int i_valido, int r_valido) {
    mt_passo_t *p = mt__novo_passo(f);
    p->tipo = MT_OPERACAO;
    strncpy(p->acao, acao, MT_MAX_ACAO - 1);
    strncpy(p->pc,   pc,   MT_MAX_ROTULO - 1);
    p->n = n; p->i = i; p->r = r;
    p->n_valido = n_valido;
    p->i_valido = i_valido;
    p->r_valido = r_valido;
}

void mt_registrar_teste(mt_fita_t *f, const char *acao, const char *pc,
                         long n, long i, long r,
                         int n_valido, int i_valido, int r_valido) {
    mt_passo_t *p = mt__novo_passo(f);
    p->tipo = MT_TESTE;
    strncpy(p->acao, acao, MT_MAX_ACAO - 1);
    strncpy(p->pc,   pc,   MT_MAX_ROTULO - 1);
    p->n = n; p->i = i; p->r = r;
    p->n_valido = n_valido;
    p->i_valido = i_valido;
    p->r_valido = r_valido;
}

void mt_registrar_chamada(mt_fita_t *f, const char *acao, long n,
                           int profundidade) {
    mt_passo_t *p = mt__novo_passo(f);
    p->tipo = MT_CHAMADA;
    strncpy(p->acao, acao, MT_MAX_ACAO - 1);
    snprintf(p->pc, MT_MAX_ROTULO, "PUSH(%ld)", n);
    p->n = n; p->n_valido = 1;
    p->profundidade = profundidade;
}

void mt_registrar_retorno(mt_fita_t *f, const char *acao, long valor,
                           int profundidade) {
    mt_passo_t *p = mt__novo_passo(f);
    p->tipo = MT_RETORNO;
    strncpy(p->acao, acao, MT_MAX_ACAO - 1);
    snprintf(p->pc, MT_MAX_ROTULO, "POP→%ld", valor);
    p->r = valor; p->r_valido = 1;
    p->profundidade = profundidade;
}

void mt_registrar_fim(mt_fita_t *f, long resultado) {
    mt_passo_t *p = mt__novo_passo(f);
    p->tipo = MT_FIM;
    snprintf(p->acao, MT_MAX_ACAO, "FIM: retorna %ld", resultado);
    strncpy(p->pc, "FIM", MT_MAX_ROTULO - 1);
    p->r = resultado; p->r_valido = 1;
    f->resultado = resultado;
    f->terminou  = 1;
}

void mt_registrar_erro(mt_fita_t *f, const char *mensagem) {
    mt_passo_t *p = mt__novo_passo(f);
    p->tipo = MT_ERRO;
    strncpy(p->acao, mensagem, MT_MAX_ACAO - 1);
    strncpy(p->pc, "ERRO", MT_MAX_ROTULO - 1);
    f->terminou = 1;
}

/* --------------------------------------------------------------------------
 * Impressão
 * -------------------------------------------------------------------------- */

/* Conta caracteres visíveis em uma string UTF-8 (ignora bytes de
 * continuação 10xxxxxx). Necessário para alinhar colunas com acentos. */
static size_t mt__utf8_len(const char *s) {
    size_t n = 0;
    while (*s) {
        unsigned char c = (unsigned char)*s++;
        if ((c & 0xC0) != 0x80) n++;
    }
    return n;
}

/* Imprime string em coluna de largura fixa (em caracteres visuais). */
static void mt__print_col(const char *s, size_t largura) {
    size_t l = mt__utf8_len(s);
    fputs(s, stdout);
    if (l < largura) {
        for (size_t k = 0; k < largura - l; k++) putchar(' ');
    }
}

static void mt__formatar_var(char *dest, size_t len, long val, int valido) {
    if (valido)
        snprintf(dest, len, "%ld", val);
    else
        snprintf(dest, len, "?");
}

static const char *mt__rotulo_tipo(mt_tipo_t t) {
    switch (t) {
        case MT_INICIO:   return "INI";
        case MT_OPERACAO: return "OP";
        case MT_TESTE:    return "T";
        case MT_CHAMADA:  return "CALL";
        case MT_RETORNO:  return "RET";
        case MT_FIM:      return "FIM";
        case MT_ERRO:     return "ERR";
    }
    return "?";
}

void mt_imprimir_fita_compacta(const mt_fita_t *f) {
    printf("  ");
    for (int k = 0; k < f->n_passos; k++) {
        const mt_passo_t *p = &f->passos[k];
        printf("σ%d", p->numero);
        if (k < f->n_passos - 1) {
            const mt_passo_t *prox = &f->passos[k + 1];
            printf(" ─[%s]→ ", prox->acao);
        }
    }
    printf("\n");
}

void mt_imprimir_fita(const mt_fita_t *f) {
    /* Cabeçalho. */
    printf("\n");
    printf("╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║ FITA DA MÁQUINA DE TRAÇOS                                            ║\n");
    printf("║ ");
    mt__print_col(f->titulo, 68);
    printf(" ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");

    /* Fita linear compacta. */
    printf("Fita (forma compacta):\n");
    mt_imprimir_fita_compacta(f);

    /* Detalhamento passo a passo. */
    printf("\nDetalhamento dos estados:\n");
    printf("  ────────┬──────┬────────────┬────────────────────────────────┬─────┬─────┬─────\n");
    printf("   passo  │ tipo │ pc         │ ação                           │  n  │  i  │  r  \n");
    printf("  ────────┼──────┼────────────┼────────────────────────────────┼─────┼─────┼─────\n");

    char sn[16], si[16], sr[16];
    for (int k = 0; k < f->n_passos; k++) {
        const mt_passo_t *p = &f->passos[k];
        mt__formatar_var(sn, sizeof sn, p->n, p->n_valido);
        mt__formatar_var(si, sizeof si, p->i, p->i_valido);
        mt__formatar_var(sr, sizeof sr, p->r, p->r_valido);

        char ident[64] = "";
        for (int d = 0; d < p->profundidade && d < 10; d++) {
            strncat(ident, "  ", sizeof(ident) - strlen(ident) - 1);
        }
        char acao_ident[MT_MAX_ACAO + 64];
        snprintf(acao_ident, sizeof acao_ident, "%s%s", ident, p->acao);

        char snum[16];
        snprintf(snum, sizeof snum, "σ%-4d", p->numero);

        printf("   ");
        mt__print_col(snum, 6);
        printf(" │ ");
        mt__print_col(mt__rotulo_tipo(p->tipo), 4);
        printf(" │ ");
        mt__print_col(p->pc, 10);
        printf(" │ ");
        mt__print_col(acao_ident, 30);
        printf(" │ ");
        mt__print_col(sn, 3);
        printf(" │ ");
        mt__print_col(si, 3);
        printf(" │ ");
        mt__print_col(sr, 3);
        printf("\n");
    }
    printf("  ────────┴──────┴────────────┴────────────────────────────────┴─────┴─────┴─────\n");

    if (f->terminou) {
        printf("  => Execução terminou. Resultado: %ld\n", f->resultado);
    } else {
        printf("  => Execução não registrada até o fim.\n");
    }
    printf("\n");
}

/* --------------------------------------------------------------------------
 * Comparação de fitas (equivalência forte)
 * -------------------------------------------------------------------------- */

int mt_comparar_fitas(const mt_fita_t *a, const mt_fita_t *b) {
    printf("\n╔══════════════════════════════════════════════════════════════════════╗\n");
    printf("║ COMPARAÇÃO DE FITAS                                                  ║\n");
    printf("╚══════════════════════════════════════════════════════════════════════╝\n");
    printf("  Fita A: %s\n", a->titulo);
    printf("  Fita B: %s\n", b->titulo);

    if (a->n_passos != b->n_passos) {
        printf("  [×] Tamanhos DIFEREM: A tem %d passos, B tem %d passos.\n",
               a->n_passos, b->n_passos);
        int min = a->n_passos < b->n_passos ? a->n_passos : b->n_passos;
        for (int k = 0; k < min; k++) {
            const mt_passo_t *pa = &a->passos[k];
            const mt_passo_t *pb = &b->passos[k];
            if (pa->tipo != pb->tipo ||
                strcmp(pa->acao, pb->acao) != 0 ||
                pa->n != pb->n || pa->i != pb->i || pa->r != pb->r) {
                printf("  [×] Primeira divergência no passo σ%d:\n", k);
                printf("        A: ação='%s' estado=(n=%ld,i=%ld,r=%ld)\n",
                       pa->acao, pa->n, pa->i, pa->r);
                printf("        B: ação='%s' estado=(n=%ld,i=%ld,r=%ld)\n",
                       pb->acao, pb->n, pb->i, pb->r);
                break;
            }
        }
        printf("  Conclusão: programas NÃO são fortemente equivalentes.\n\n");
        return 0;
    }

    for (int k = 0; k < a->n_passos; k++) {
        const mt_passo_t *pa = &a->passos[k];
        const mt_passo_t *pb = &b->passos[k];
        if (pa->tipo != pb->tipo ||
            strcmp(pa->acao, pb->acao) != 0 ||
            pa->n != pb->n || pa->i != pb->i || pa->r != pb->r) {
            printf("  [×] Divergência no passo σ%d:\n", k);
            printf("        A: ação='%s' estado=(n=%ld,i=%ld,r=%ld)\n",
                   pa->acao, pa->n, pa->i, pa->r);
            printf("        B: ação='%s' estado=(n=%ld,i=%ld,r=%ld)\n",
                   pb->acao, pb->n, pb->i, pb->r);
            printf("  Conclusão: programas NÃO são fortemente equivalentes.\n\n");
            return 0;
        }
    }
    printf("  [✓] As %d posições da fita coincidem em ação e estado.\n",
           a->n_passos);
    printf("  Conclusão: programas SÃO fortemente equivalentes.\n\n");
    return 1;
}
