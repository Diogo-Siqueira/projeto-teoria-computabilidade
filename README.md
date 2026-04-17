# Trabalho de Teoria da Computação — Função Fatorial em C

Este projeto implementa a função fatorial em **três estilos distintos** (monolítico, iterativo e recursivo) em **C**, e apresenta uma **análise formal** dos quatro programas por meio de uma **Máquina de Traços** implementada como módulo próprio. Inclui um caso de **equivalência forte** e um caso de **não-equivalência**, ambos verificados automaticamente pela MT.

## 1. Função computada

Seja `f : N → N` definida por:

```
f(0) = 1
f(n) = 1 · 2 · 3 · … · n,   para n > 0
```

Equivalentemente, em forma recorrente:

```
f(0) = 1
f(n) = n · f(n − 1),   para n > 0
```

### Justificativa da escolha

A função fatorial foi escolhida porque satisfaz simultaneamente cinco critérios importantes para este trabalho:

1. **Totalidade** sobre `N` — sempre termina para qualquer `n ≥ 0`.
2. **Definição recursiva canônica** — o caso base e o passo indutivo são imediatos, facilitando a versão recursiva.
3. **Definição iterativa natural** — produto `1·2·…·n` se traduz diretamente em um laço com atualização explícita de estado.
4. **Estado observável pequeno** (3 variáveis: `n, i, r`) — mantém as fitas da Máquina de Traços legíveis para apresentação em sala.
5. **Permite o estilo monolítico com `goto`** sem distorção — o fluxo com rótulos `L1…L5` espelha exatamente a estrutura formal de programas monolíticos do livro-texto (Menezes/Diverio).

### Entradas, saídas e exemplos

- **Entrada:** inteiro `n ≥ 0` (`long` em C).
- **Saída:** `f(n)` — também um `long` (exato até `n = 20`; para `n ≥ 21` há overflow silencioso, limitação inerente ao tipo).
- **Entrada inválida:** `n < 0` causa `exit(1)` com mensagem de erro no `stderr`.

| n  | f(n)        |
|----|-------------|
| 0  | 1           |
| 1  | 1           |
| 2  | 2           |
| 3  | 6           |
| 4  | 24          |
| 5  | 120         |
| 10 | 3628800     |
| 20 | 2432902008176640000 |

## 2. Estrutura do projeto

```
projeto/
├── Makefile                    — alvos: all, run, exemplos, clean, help
├── README.md                   — este arquivo
├── docs/
│   └── ANALISE_FORMAL.md       — modelagem formal, MT, equivalência,
│                                 não-equivalência e uso de IA
├── src/
│   ├── programas.h             — declarações dos 4 programas
│   ├── maquina_tracos.h        — API da Máquina de Traços
│   ├── maquina_tracos.c        — implementação da MT (fita linear,
│   │                             detalhamento, comparação)
│   ├── monolitico.c            — fatorial monolítico (goto real)
│   ├── iterativo.c             — fatorial iterativo (while)
│   ├── recursivo.c             — fatorial recursivo (caso base + passo)
│   ├── iterativo_modificado.c  — variante defeituosa (caso de
│   │                             não-equivalência)
│   └── main.c                  — orquestração, demonstrações,
│                                 normalização e comparações
├── exemplos/
│   ├── execucao_n0.txt
│   ├── execucao_n3.txt
│   ├── execucao_n4.txt
│   └── execucao_n5.txt
└── bin/                        — gerado pelo make (executável + .o)
```

## 3. Compilação e execução

### Pré-requisitos

- `gcc` (testado com GCC 13.3) ou qualquer compilador C11 compatível.
- `make` (GNU Make).

### Compilar

```bash
make all
```

Compila com `-std=c11 -Wall -Wextra -Wpedantic -O2` e gera o binário `bin/fatorial`. **Zero warnings** na compilação.

### Executar

```bash
make run           # executa com n = 5 (padrão)
make run N=7       # executa com n = 7
```

Ou diretamente:

```bash
./bin/fatorial 4
```

### Gerar exemplos

```bash
make exemplos
```

Produz `exemplos/execucao_n{0,3,4,5}.txt` com a demonstração completa capturada para cada entrada.

### Limpar

```bash
make clean
```

## 4. O que a execução demonstra

A demonstração executada por `./bin/fatorial <n>` realiza, nessa ordem:

1. **Verificação empírica** — tabela conferindo que monolítico, iterativo e recursivo produzem o mesmo resultado para `n = 0…10`.
2. **Traços completos** — a fita da Máquina de Traços para cada um dos três programas, no formato linear (`σ₀ ─[a₁]→ σ₁ ─[a₂]→ …`) seguida do detalhamento estado a estado.
3. **Caso de equivalência forte** — aplica normalização às fitas do monolítico e do iterativo (renomeação de rótulos internos + unificação dos testes duais `T2` e `T2'`) e verifica, passo a passo, que as fitas coincidem em ação e estado. A MT imprime: **"[✓] As N posições da fita coincidem em ação e estado. Conclusão: programas SÃO fortemente equivalentes."**
4. **Caso de não-equivalência** — compara o iterativo correto com o iterativo modificado (condição trocada de `i<=n` para `i<n`). A MT identifica o ponto exato de divergência e imprime: **"[×] Primeira divergência no passo σk… Conclusão: programas NÃO são fortemente equivalentes."**
5. **Tratamento de entrada inválida** — comportamento para `n < 0`.

## 5. Máquina de Traços — destaque arquitetural

A MT **não está embutida** em cada programa. Ela é um **módulo próprio** (`maquina_tracos.h/c`) que expõe uma API para registro de passos:

```c
mt_registrar_inicio(&fita, "L1", n);
mt_registrar_teste(&fita, "T1: n<0 → falso", "L2", n,i,r, ...);
mt_registrar_operacao(&fita, "O1: r:=1 ; O2: i:=1", "L3", n,i,r, ...);
mt_registrar_chamada(&fita, "CALL fat_rec(3)", 3, profundidade);
mt_registrar_retorno(&fita, "RET 6", 6, profundidade);
mt_registrar_fim(&fita, resultado);
```

E também:

- `mt_imprimir_fita(&f)` — cabeçalho, fita linear compacta e tabela detalhada.
- `mt_imprimir_fita_compacta(&f)` — apenas a linha `σ₀ ─[a₁]→ σ₁ …`.
- `mt_comparar_fitas(&a, &b)` — compara passo a passo e conclui equivalência/não-equivalência com o ponto de divergência.

Essa separação é o que permite:
- reutilizar a mesma MT para os 4 programas;
- **normalizar** fitas antes de comparar (essencial para mostrar que o monolítico com `L1…L5` é fortemente equivalente ao iterativo com pontos de controle abstratos);
- realizar a comparação automaticamente, sem depender de inspeção visual.

## 6. Onde está cada requisito da lauda

| Requisito | Arquivo/seção |
|-----------|---------------|
| Função computada definida e justificada | `README.md` §1, `docs/ANALISE_FORMAL.md` §1 |
| Modelagem formal (variáveis, operações, testes) | `docs/ANALISE_FORMAL.md` §2 |
| Programa **monolítico** com `goto` | `src/monolitico.c` |
| Programa **iterativo** com laço explícito | `src/iterativo.c` |
| Programa **recursivo** com caso base | `src/recursivo.c` |
| Exemplos de execução | `exemplos/execucao_nX.txt` |
| **Máquina de Traços implementada** | `src/maquina_tracos.{h,c}` |
| Saída no formato de **fita** (linear) | `mt_imprimir_fita_compacta` |
| Caso de **equivalência forte** | `docs/ANALISE_FORMAL.md` §5, `main.c::demonstrar_equivalencia_forte` |
| Caso de **não-equivalência** | `docs/ANALISE_FORMAL.md` §6, `main.c::demonstrar_nao_equivalencia` |
| Versão monolítica **normalizada** | `main.c::normalizar_monolitico` |
| Documentação do **uso de IA** | `docs/ANALISE_FORMAL.md` §7 |

## 7. Notas importantes

- **Uso intencional de `goto`**: o monolítico usa `goto` nativo de C, com `goto` explícito após cada bloco — inclusive os que cairiam por fall-through — para garantir que cada rótulo `L1…L5, L99` seja **visivelmente utilizado**. Isso é didático: cada rótulo aparece no código **e** na fita da MT.
- **`IterativoModificado` é defeituoso por desígnio**: serve apenas para ilustrar a não-equivalência. **Não use como implementação real do fatorial.**
- **Limites práticos**: `MT_MAX_PASSOS = 256` cobre entradas até `n ≈ 64` sem problemas. Para entradas maiores, basta aumentar a constante em `maquina_tracos.h`. O fatorial em si sobrecarrega o `long` a partir de `n = 21`.

## 8. Uso de Inteligência Artificial

Este projeto contou com o suporte de Inteligência Artificial (Gemini, Google) durante o seu ciclo de desenvolvimento. A I.A. foi utilizada estritamente como uma ferramenta de consulta e suporte técnico, auxiliando em:

    Definição Arquitetural: Consulta sobre a melhor estrutura para a representação dos estados (σ) e transições (a) na fita da máquina.

    Lógica de Normalização: Apoio na fundamentação teórica para traduzir rótulos específicos (ex: L1, L2) em estados genéricos (ex: INI, VAL) para permitir a comparação entre paradigmas.

    Depuração e Casos de Erro: Auxílio na criação do iterativo_modificado.c, uma versão propositadamente defeituosa para validar a capacidade de detecção de não-equivalência do sistema.

    Documentação Técnica: Suporte na redação dos comentários acadêmicos e na estruturação deste guia.
