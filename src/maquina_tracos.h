/* ==========================================================================
 * maquina_tracos.h
 * --------------------------------------------------------------------------
 * Máquina de Traços (MT) — módulo dedicado à geração, armazenamento e
 * apresentação das cadeias de execução dos programas analisados.
 *
 * A MT é alimentada pelos programas instrumentados (monolitico, iterativo,
 * recursivo, iterativo_modificado). Cada programa registra, passo a passo,
 * a operação ou teste executado e o estado resultante. Ao final, a MT
 * imprime a fita na forma linear similar à fita de uma Máquina de Turing:
 *
 *    σ₀ ─[a₁]→ σ₁ ─[a₂]→ σ₂ ─[a₃]→ … ─[aₘ]→ σₘ
 *
 * seguida do detalhamento de cada estado.
 * ==========================================================================
 */
#ifndef MAQUINA_TRACOS_H
#define MAQUINA_TRACOS_H

#include <stddef.h>

#define MT_MAX_PASSOS 256
#define MT_MAX_ROTULO 32
#define MT_MAX_ACAO   64
#define MT_MAX_TITULO 128

typedef enum {
    MT_INICIO,      /* estado inicial, sem ação anterior */
    MT_OPERACAO,    /* atribuição (O1, O2, ...)           */
    MT_TESTE,       /* avaliação de teste (T1, T2, ...)   */
    MT_CHAMADA,     /* empilha ativação (recursão)        */
    MT_RETORNO,     /* desempilha ativação (recursão)     */
    MT_FIM,         /* ponto final de retorno             */
    MT_ERRO         /* entrada inválida                   */
} mt_tipo_t;

typedef struct {
    int         numero;
    mt_tipo_t   tipo;
    char        acao[MT_MAX_ACAO];
    char        pc[MT_MAX_ROTULO];
    long        n, i, r;
    int         n_valido, i_valido, r_valido;
    int         profundidade;
} mt_passo_t;

typedef struct {
    char        titulo[MT_MAX_TITULO];
    mt_passo_t  passos[MT_MAX_PASSOS];
    int         n_passos;
    long        resultado;
    int         terminou;
} mt_fita_t;

/* ---- API pública ---------------------------------------------------- */

void mt_iniciar(mt_fita_t *f, const char *titulo);
void mt_registrar_inicio(mt_fita_t *f, const char *pc, long n);
void mt_registrar_operacao(mt_fita_t *f, const char *acao, const char *pc,
                            long n, long i, long r,
                            int n_valido, int i_valido, int r_valido);
void mt_registrar_teste(mt_fita_t *f, const char *acao, const char *pc,
                         long n, long i, long r,
                         int n_valido, int i_valido, int r_valido);
void mt_registrar_chamada(mt_fita_t *f, const char *acao, long n,
                           int profundidade);
void mt_registrar_retorno(mt_fita_t *f, const char *acao, long valor,
                           int profundidade);
void mt_registrar_fim(mt_fita_t *f, long resultado);
void mt_registrar_erro(mt_fita_t *f, const char *mensagem);

void mt_imprimir_fita(const mt_fita_t *f);
void mt_imprimir_fita_compacta(const mt_fita_t *f);
int  mt_comparar_fitas(const mt_fita_t *a, const mt_fita_t *b);

#endif /* MAQUINA_TRACOS_H */
