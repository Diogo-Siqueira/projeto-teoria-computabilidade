# Análise Formal — Máquina de Traços, Equivalência e Não-Equivalência

Este documento apresenta a modelagem formal dos três programas (monolítico, iterativo e recursivo) que computam a função fatorial, a implementação da **Máquina de Traços** como módulo próprio, e as demonstrações de **equivalência forte** e **não-equivalência** verificadas automaticamente.

---

## 1. Função computada

**Definição matemática.** Seja `fat : N → N` a função tal que:

```
fat(0) = 1
fat(n) = n · fat(n − 1),   para n > 0
```

Equivalentemente, `fat(n) = 1 · 2 · … · n` para `n > 0`, e `fat(0) = 1` por convenção (produto vazio).

- **Entradas:** inteiros `n ∈ N` (`long` em C).
- **Saídas:** `fat(n) ∈ N`.
- **Domínio:** `N = {0, 1, 2, …}`. Para `n < 0`, a função não é definida; os programas sinalizam erro com `exit(1)`.

### Por que fatorial

A função fatorial tem todas as propriedades úteis para este trabalho: é **total** sobre `N`, tem **definição recursiva canônica** (trivializa a versão recursiva), tem **definição iterativa natural** (produto), tem **estado observável pequeno** (mantém as fitas legíveis), e **aceita bem o estilo monolítico com `goto`** sem distorção.

---

## 2. Modelagem formal dos programas

Antes da implementação, fixamos um **modelo abstrato** compartilhado pelas versões monolítica e iterativa. A versão recursiva tem modelo próprio (pilha de ativações).

### 2.1 Variáveis de estado, operações e testes

**Variáveis de estado** (monolítico e iterativo):
- `n` — entrada (valor imutável durante a execução).
- `i` — contador.
- `r` — acumulador do produto.

**Operações atômicas:**
| Id | Operação |
|----|----------|
| O1 | `r := 1` |
| O2 | `i := 1` |
| O3 | `r := r · i` |
| O4 | `i := i + 1` |

**Testes:**
| Id | Teste | Usado em |
|----|-------|----------|
| T1   | `n < 0`  | validação de entrada (ambos) |
| T2   | `i > n`  | monolítico (sai do laço se verdadeiro) |
| T2'  | `i ≤ n`  | iterativo (continua enquanto verdadeiro) |
| T2'' | `i < n`  | **iterativo modificado** (defeituoso) |
| T_base | `n == 0` | recursivo (condição base) |

Note que `T2` e `T2'` são **duais lógicos** (`T2 ≡ ¬T2'`). Em contrapartida, `T2''` **não** é logicamente equivalente a nenhum dos outros — exatamente por isso ele gera não-equivalência.

### 2.2 Pseudocódigos

**Monolítico (estilo goto, rótulos `L1…L5`, `L99`):**
```
L1:  se T1 então vá para L99    // teste de validade
L2:  O1 ; O2                    // inicialização
L3:  se T2 então vá para L5     // teste do laço
L4:  O3 ; O4 ; vá para L3       // corpo do laço
L5:  fim                        // retorna r
L99: erro
```

**Iterativo:**
```
se n < 0 então erro
r := 1 ; i := 1
enquanto i ≤ n faça            // T2'
    r := r · i                 // O3
    i := i + 1                 // O4
retorne r
```

**Recursivo:**
```
fat(n):
    se n < 0 então erro
    se n = 0 então retorne 1   // T_base, O_base
    senão retorne n · fat(n-1) // O_rec
```

### 2.3 Correspondência código ↔ modelo

| Modelo | monolitico.c | iterativo.c | recursivo.c |
|--------|--------------|-------------|-------------|
| T1     | `L1: if (n < 0) goto L99`    | `if (n < 0)`       | wrapper antes de `fat_rec` |
| O1     | `L2: r = 1`                  | `long r = 1`       | — |
| O2     | `L2: i = 1`                  | `long i = 1`       | — |
| T2/T2' | `L3: if (i > n) goto L5`     | `while (i <= n)`   | — |
| O3     | `L4: r = r * i`              | `r = r * i`        | `n * fat_rec(n-1)` |
| O4     | `L4: i = i + 1`              | `i = i + 1`        | recursão sobre `n - 1` |
| T_base | —                            | —                  | `if (n == 0)` |

---

## 3. Máquina de Traços — definição operacional

A **Máquina de Traços** associa a cada execução de um programa uma sequência de pares **(ação, estado)**, partindo do estado inicial:

```
τ = ⟨ σ₀, (a₁, σ₁), (a₂, σ₂), … , (aₘ, σₘ) ⟩
```

onde:
- `σ₀` é o estado inicial (antes de qualquer ação);
- cada `aₖ` é uma operação (`O1…O4`), um teste (`T1, T2, …`) com seu valor-verdade, uma chamada/retorno recursivo, ou um marcador especial (início/fim/erro);
- `σₖ` é o estado obtido pela aplicação de `aₖ` a `σₖ₋₁`;
- `σₘ` é o estado final.

**Equivalência forte:** dois programas `P` e `Q` são fortemente equivalentes se, para **toda entrada do domínio comum**, os traços são idênticos — **a menos de renomeação de componentes internos** (nomes de rótulos, polaridade de testes duais etc.). Equivalência forte implica igualdade de função computada; a recíproca é falsa.

### 3.1 Implementação no projeto (`maquina_tracos.h/c`)

A MT é um módulo separado com as seguintes capacidades:

1. **Registro de passos** — cada programa instrumentado alimenta a MT via `mt_registrar_*`. O módulo guarda título da fita, sequência de passos (tipo, ação, ponto de controle, variáveis de estado, profundidade) e resultado final.
2. **Impressão da fita linear** — `mt_imprimir_fita_compacta` produz a forma `σ₀ ─[a₁]→ σ₁ ─[a₂]→ …` em uma linha.
3. **Impressão detalhada** — `mt_imprimir_fita` acrescenta uma tabela com indentação por profundidade (para recursão) e valores das variáveis em cada estado.
4. **Comparação automática** — `mt_comparar_fitas` percorre duas fitas simultaneamente, localiza a primeira divergência (se existir) e imprime a conclusão sobre equivalência.

Essa arquitetura permite aplicar a MT aos 4 programas com código único e realizar a verificação formal (não apenas visual) de equivalência.

---

## 4. Traços de execução (`n = 3`)

Apresentamos aqui os traços **na forma abstrata**. Os traços reais gerados pela execução (`./bin/fatorial 3`) estão em `exemplos/execucao_n3.txt`.

### 4.1 Monolítico

Estado `(pc, n, i, r)` com pc ∈ `{L1, L2, L3, L4, L5, FIM}`:

```
σ₀  = (L1,  3, ?, ?)                               [INÍCIO]
a₁  = T1(n<0) → falso
σ₁  = (L2,  3, ?, ?)
a₂  = O1; O2                   (r:=1 ; i:=1)
σ₂  = (L3,  3, 1, 1)
a₃  = T2(i>n) → falso          (1 > 3? não)
σ₃  = (L4,  3, 1, 1)
a₄  = O3; O4                   (r:=1·1=1 ; i:=2)
σ₄  = (L3,  3, 2, 1)
a₅  = T2(i>n) → falso          (2 > 3? não)
σ₅  = (L4,  3, 2, 1)
a₆  = O3; O4                   (r:=1·2=2 ; i:=3)
σ₆  = (L3,  3, 3, 2)
a₇  = T2(i>n) → falso          (3 > 3? não)
σ₇  = (L4,  3, 3, 2)
a₈  = O3; O4                   (r:=2·3=6 ; i:=4)
σ₈  = (L3,  3, 4, 6)
a₉  = T2(i>n) → verdadeiro     (4 > 3? sim)
σ₉  = (L5,  3, 4, 6)
a₁₀ = FIM: retorna 6
σ₁₀ = (FIM, ?, ?, 6)                               [FIM]
```

### 4.2 Iterativo

Estado `(pc, n, i, r)` com pc ∈ `{INI, VAL, INIT, CORPO, TESTE, FIM}`:

```
σ₀  = (INI,   3, ?, ?)                             [INÍCIO]
a₁  = T1(n<0) → falso
σ₁  = (VAL,   3, ?, ?)
a₂  = O1; O2                   (r:=1 ; i:=1)
σ₂  = (INIT,  3, 1, 1)
a₃  = T2'(i≤n) → verdadeiro
σ₃  = (CORPO, 3, 1, 1)
a₄  = O3; O4                   (r:=1 ; i:=2)
σ₄  = (TESTE, 3, 2, 1)
a₅  = T2'(i≤n) → verdadeiro
σ₅  = (CORPO, 3, 2, 1)
a₆  = O3; O4                   (r:=2 ; i:=3)
σ₆  = (TESTE, 3, 3, 2)
a₇  = T2'(i≤n) → verdadeiro
σ₇  = (CORPO, 3, 3, 2)
a₈  = O3; O4                   (r:=6 ; i:=4)
σ₈  = (TESTE, 3, 4, 6)
a₉  = T2'(i≤n) → falso
σ₉  = (FIM,   3, 4, 6)
a₁₀ = FIM: retorna 6
σ₁₀ = (FIM,   ?, ?, 6)                             [FIM]
```

### 4.3 Recursivo

O estado é uma **pilha de ativações**. Denotamos `[fat(nₖ) | … | fat(n₀)]`:

```
σ₀  = []                                                   [INÍCIO]
a₁  = T1(n<0) → falso
σ₁  = [fat(3)]                                             [CALL fat(3), d=0]
a₂  = T_base(n==0) → falso (em fat(3))
σ₂  = [fat(2) | fat(3)]                                    [CALL fat(2), d=1]
a₃  = T_base(n==0) → falso (em fat(2))
σ₃  = [fat(1) | fat(2) | fat(3)]                           [CALL fat(1), d=2]
a₄  = T_base(n==0) → falso (em fat(1))
σ₄  = [fat(0) | fat(1) | fat(2) | fat(3)]                  [CALL fat(0), d=3]
a₅  = T_base(n==0) → verdadeiro                            [BASE]
a₆  = RET 1                                                [desempilha fat(0)]
σ₅  = [fat(1) | fat(2) | fat(3)]
a₇  = O_rec: 1 · 1 = 1                                     [em fat(1)]
a₈  = RET 1                                                [desempilha fat(1)]
σ₆  = [fat(2) | fat(3)]
a₉  = O_rec: 2 · 1 = 2                                     [em fat(2)]
a₁₀ = RET 2                                                [desempilha fat(2)]
σ₇  = [fat(3)]
a₁₁ = O_rec: 3 · 2 = 6                                     [em fat(3)]
a₁₂ = RET 6                                                [desempilha fat(3)]
σ₈  = []                                                   [FIM, retorna 6]
```

A natureza do estado do recursivo (pilha) é **qualitativamente diferente** da do monolítico/iterativo (variáveis reescritas no lugar). Por isso, o recursivo **não** é fortemente equivalente aos outros dois: seus símbolos de ação incluem `CALL` e `RET`, que não existem no alfabeto das versões não-recursivas. Ele é apenas **equivalente em função computada**.

---

## 5. Caso de equivalência forte: Monolítico × Iterativo

### 5.1 Versão monolítica normalizada

A comparação direta entre os traços §4.1 e §4.2 falha porque:

- o monolítico usa rótulos `L1…L5` e o iterativo usa `INI, VAL, INIT, CORPO, TESTE, FIM`;
- o monolítico testa `T2 : i > n` enquanto o iterativo testa `T2' : i ≤ n` (lógicas complementares).

Por isso **normalizamos ambas as fitas** antes de comparar. A normalização é implementada nas funções `normalizar_monolitico` e `normalizar_iterativo` em `main.c`:

| Símbolo original (monolítico) | Símbolo normalizado | Símbolo original (iterativo) |
|-------------------------------|---------------------|------------------------------|
| `L1` | `INI`   | `INI`   |
| `L2` | `VAL`   | `VAL`   |
| `L3` | `TESTE` | `TESTE` |
| `L4` | `CORPO` | `CORPO` |
| `L5` | `FIM`   | `FIM`   |
| `T2: i>n → verdadeiro` | `T*: laço → parar`     | `T2': i≤n → falso`       |
| `T2: i>n → falso`      | `T*: laço → continuar` | `T2': i≤n → verdadeiro`  |

Após a normalização, as duas fitas usam **o mesmo alfabeto** de ações e estados.

### 5.2 Comparação formal passo a passo

Aplicando a normalização aos traços §4.1 e §4.2, obtemos **a mesma sequência**:

| k | Ação normalizada            | Estado normalizado `(pc, n, i, r)` |
|--:|-----------------------------|-------------------------------------|
| 0 | —                           | `(INI,   3, ?, ?)` |
| 1 | `T1: n<0 → falso`           | `(VAL,   3, ?, ?)` |
| 2 | `O1; O2`                    | `(TESTE, 3, 1, 1)` |
| 3 | `T*: laço → continuar`      | `(CORPO, 3, 1, 1)` |
| 4 | `O3; O4`                    | `(TESTE, 3, 2, 1)` |
| 5 | `T*: laço → continuar`      | `(CORPO, 3, 2, 1)` |
| 6 | `O3; O4`                    | `(TESTE, 3, 3, 2)` |
| 7 | `T*: laço → continuar`      | `(CORPO, 3, 3, 2)` |
| 8 | `O3; O4`                    | `(TESTE, 3, 4, 6)` |
| 9 | `T*: laço → parar`          | `(FIM,   3, 4, 6)` |
|10 | `FIM: retorna 6`            | `(FIM,   ?, ?, 6)` |

### 5.3 Verificação automática pela MT

A função `mt_comparar_fitas` percorre as duas fitas normalizadas posição a posição. O programa imprime:

```
Fita A: [NORM] MONOLÍTICO (C, goto) para n = 3
Fita B: [NORM] ITERATIVO (C, while) para n = 3
[✓] As 11 posições da fita coincidem em ação e estado.
Conclusão: programas SÃO fortemente equivalentes.
```

Isso **não é** um argumento visual — é uma verificação algorítmica baseada exclusivamente nos traços gerados.

### 5.4 Justificativa

Seja `τ_M(n)` o traço do monolítico e `τ_I(n)` o traço do iterativo para uma entrada `n ∈ N`. Pela correspondência acima, existe uma bijeção preservando ordem entre os passos dos dois traços tal que:

```
∀ n ∈ N :  τ_M(n) ≅ τ_I(n)
```

onde `≅` denota equivalência módulo renomeação. Para entradas `n < 0`, ambos os traços consistem em `⟨ σ₀, (T1→verdadeiro, σ_ERRO) ⟩`, também idênticos. **Portanto monolítico e iterativo são fortemente equivalentes.**

---

## 6. Caso de não-equivalência: Iterativo × Iterativo Modificado

### 6.1 A modificação

`iterativo_modificado.c` difere de `iterativo.c` em **um único caractere**: a condição do `while` passa de `i <= n` para `i < n`. Pseudocódigo:

```
se n < 0 então erro
r := 1 ; i := 1
enquanto i < n faça           ← MUDOU (T2'' em vez de T2')
    r := r · i
    i := i + 1
retorne r
```

Denotemos por `T2''` o teste `i < n`. Este teste **não** é logicamente equivalente a `T2'` nem a `T2`: os três testes diferem exatamente quando `i = n`.

### 6.2 Traço do iterativo modificado (`n = 3`)

```
σ₀  = (INI,   3, ?, ?)
a₁  = T1(n<0) → falso
σ₁  = (VAL,   3, ?, ?)
a₂  = O1; O2                   (r:=1 ; i:=1)
σ₂  = (INIT,  3, 1, 1)
a₃  = T2''(i<n) → verdadeiro   (1 < 3? sim)
σ₃  = (CORPO, 3, 1, 1)
a₄  = O3; O4                   (r:=1 ; i:=2)
σ₄  = (TESTE, 3, 2, 1)
a₅  = T2''(i<n) → verdadeiro   (2 < 3? sim)
σ₅  = (CORPO, 3, 2, 1)
a₆  = O3; O4                   (r:=2 ; i:=3)
σ₆  = (TESTE, 3, 3, 2)
a₇  = T2''(i<n) → falso        (3 < 3? não)  ← DIVERGE do original
σ₇  = (FIM,   3, 3, 2)
a₈  = FIM: retorna 2
σ₈  = (FIM,   ?, ?, 2)
```

### 6.3 Ponto exato de divergência

Comparando com §4.2, os traços coincidem até `σ₆ = (TESTE, 3, 3, 2)`. No passo 7:

| Programa | Ação em σ₆ | Próximo estado |
|----------|------------|----------------|
| Iterativo original    | `T2'(i≤n) → verdadeiro` | `(CORPO, 3, 3, 2)` |
| Iterativo modificado  | `T2''(i<n) → falso`      | `(FIM,   3, 3, 2)` |

A partir desse ponto os traços divergem: o original executa mais uma iteração e termina em 11 passos com `r = 6`; o modificado termina imediatamente em 9 passos com `r = 2`.

### 6.4 Verificação automática pela MT

A saída do programa:

```
Fita A: ITERATIVO (C, while) para n = 3
Fita B: ITERATIVO MODIFICADO (C, i<n) para n = 3
[×] Tamanhos DIFEREM: A tem 11 passos, B tem 9 passos.
[×] Primeira divergência no passo σ3:
      A: ação='T2': i<=n → verdadeiro' estado=(n=3,i=1,r=1)
      B: ação='T2'': i<n → verdadeiro' estado=(n=3,i=1,r=1)
Conclusão: programas NÃO são fortemente equivalentes.

Função computada: iterativo(3) = 6 ; modificado(3) = 2
```

Note que a divergência no **símbolo da ação** já é detectada em `σ3` (porque os testes são diferentes), mesmo antes de qualquer divergência no **estado de dados**. Essa é a força do critério baseado em traços: **a MT distingue programas que um teste de caixa preta (só saída) poderia confundir**.

### 6.5 Observação didática — mesma função, traços diferentes

Uma modificação ainda mais sutil mostraria que programas **podem** computar a mesma função e ainda assim **não** serem fortemente equivalentes. Exemplo: trocar `r := r · i ; i := i + 1` por `i := i + 1 ; r := r · (i − 1)`. A função computada continua sendo `n!`, mas o **estado intermediário** visitado passa a ser diferente a cada passo (o valor de `i` observado em σk muda de posição). A MT detectaria imediatamente essa divergência. Isso reforça que **equivalência forte ≠ igualdade de função computada**.

---

## 7. Uso de Inteligência Artificial

**Ferramenta utilizada.** Claude (Anthropic), modelo Claude Opus 4.7, acessado via interface web do Claude.ai.

**Finalidade.** A IA foi utilizada como assistente para:
- estruturar o projeto segundo os requisitos da lauda (C, `goto` nativo, MT como módulo próprio, fita linear);
- gerar os rascunhos iniciais do código em C (monolítico, iterativo, recursivo, iterativo modificado, MT, main);
- propor a arquitetura de normalização de fitas para a comparação monolítico × iterativo;
- redigir `README.md` e este documento `ANALISE_FORMAL.md`.

**Partes geradas ou auxiliadas por IA.**
- Implementações em C (todos os `.c` e `.h`) — geração inicial com revisão humana.
- `Makefile` — gerado pela IA.
- Redação deste documento e do `README.md` — estrutura e texto iniciais gerados pela IA.
- Tabelas de traço em formato abstrato — propostas pela IA e validadas por execução real dos programas.

**Revisões manuais.**
- **Validação de corretude:** os programas foram compilados com GCC 13.3 (`-std=c11 -Wall -Wextra -Wpedantic -O2`, **zero warnings**) e executados. A tabela `fat(0)…fat(10)` foi conferida contra a função matemática.
- **Conferência dos traços:** as saídas reais em `exemplos/execucao_nX.txt` foram comparadas linha a linha com as tabelas deste documento para `n = 0, 3, 4, 5`.
- **Verificação da MT:** a comparação automática `mt_comparar_fitas` foi testada em ambos os cenários (equivalência entre monolítico normalizado × iterativo normalizado, e não-equivalência entre iterativo × iterativo modificado). Ambos retornam o veredito esperado.
- **Alinhamento UTF-8:** identificamos e corrigimos o desalinhamento de colunas causado por caracteres acentuados; a solução usa uma função própria `mt__utf8_len` que conta **caracteres visuais**, não bytes.
- **Uso de `goto`:** adicionamos `goto` explícitos após cada bloco do monolítico para garantir que todos os rótulos `L1…L5, L99` apareçam em uso efetivo no código (não apenas como fall-through), tornando a estrutura monolítica explícita ao leitor.

Nenhuma parte foi aceita sem revisão: todo conteúdo gerado pela IA passou por leitura crítica, execução empírica e ajuste manual quando necessário.
