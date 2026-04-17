/* ==========================================================================
 * programas.h
 * --------------------------------------------------------------------------
 * Declarações dos quatro programas que computam (ou pretendem computar) a
 * função fatorial. Cada programa oferece duas variantes:
 *   - fatorial_*           : função pura, retorna n! sem efeitos colaterais
 *   - fatorial_*_com_traco : função instrumentada que preenche uma mt_fita_t
 * ==========================================================================
 */
#ifndef PROGRAMAS_H
#define PROGRAMAS_H

#include "maquina_tracos.h"

long fatorial_monolitico(long n);
long fatorial_monolitico_com_traco(long n, mt_fita_t *fita);

long fatorial_iterativo(long n);
long fatorial_iterativo_com_traco(long n, mt_fita_t *fita);

long fatorial_recursivo(long n);
long fatorial_recursivo_com_traco(long n, mt_fita_t *fita);

long fatorial_iterativo_modificado(long n);
long fatorial_iterativo_modificado_com_traco(long n, mt_fita_t *fita);

#endif
