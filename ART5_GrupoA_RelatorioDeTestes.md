# 📋 Relatório de Testes — Simulador de CPU com ULA Combinacional
**Disciplina:** Sistemas Digitais — 2026.1

---

## ✅ T01 — Seleção de Operação

Verificação das saídas D2/D3 para cada opcode e funcionamento das três operações básicas.

### Soma (opcode `00`)

| Campo | Valor |
|---|---|
| Opcode | `00` |
| D3 / D2 | `0` / `0` |
| CD4028 ativo | Q0 = 1 |
| Resultado binário | `1001` |
| Resultado decimal | **9** |
| Display | ✅ 9 |

### Comparação (opcode `01`)

| Campo | Valor |
|---|---|
| Opcode | `01` |
| D3 / D2 | `0` / `1` |
| CD4028 ativo | Q1 = 1 |
| A > B? | **SIM** |
| Resultado | **1** |
| Display | ✅ 1 |

### Complemento de 1 (opcode `10`)

| Campo | Valor |
|---|---|
| Opcode | `10` |
| D3 / D2 | `1` / `0` |
| CD4028 ativo | Q2 = 1 |
| ~X1 / ~X0 | `0` / `1` |
| Resultado decimal | **1** |
| Display | ✅ 1 |

---

## ✅ T02 — Soma Binária

**Entradas:** A = `101` (5) · B = `011` (3) · **Esperado:** 5 + 3 = 8

| Campo | Valor |
|---|---|
| Opcode | `00` |
| D3 / D2 | `0` / `0` |
| CD4028 ativo | Q0 = 1 |
| Resultado binário | `1000` |
| Resultado decimal | **8** |
| Display | ✅ 8 |

---

## ✅ T03 — Comparação Lógica (A > B)

Quatro casos testados com diferentes combinações de A e B:

| Caso | A | B | A > B? | Display | Status |
|---|---|---|---|---|---|
| 1 | 0 | 1 | NÃO | 0 | ✅ |
| 2 | 0 | 0 | NÃO | 0 | ✅ |
| 3 | 0 | 1 | NÃO | 0 | ✅ |
| 4 | 1 | 0 | **SIM** | 1 | ✅ |

> A saída é 1 **somente** quando A = 1 e B = 0, conforme a expressão booleana `S = A AND (NOT B)`.

---

## ✅ T04 — Complemento de 1

Quatro combinações testadas com X1 e X0:

| X1 | X0 | ~X1 | ~X0 | Decimal | Display | Status |
|---|---|---|---|---|---|---|
| 1 | 1 | 0 | 0 | 0 | 0 | ✅ |
| 0 | 1 | 1 | 0 | 2 | 2 | ✅ |
| 0 | 0 | 1 | 1 | 3 | 3 | ✅ |
| 1 | 0 | 0 | 1 | 1 | 1 | ✅ |

> Todas as 4 combinações possíveis foram testadas e validadas.

---

## ⭐ T05 — Teste Exaustivo

O complemento de 1 possui **2 bits de entrada**, totalizando **4 combinações possíveis (2²)**. Todas foram cobertas no T04, atingindo **100% de cobertura**.

| X1 X0 | ~X1 ~X0 | Decimal | Resultado |
|---|---|---|---|
| 0 0 | 1 1 | 3 | ✅ |
| 0 1 | 1 0 | 2 | ✅ |
| 1 0 | 0 1 | 1 | ✅ |
| 1 1 | 0 0 | 0 | ✅ |

**Cobertura: 4/4 casos — 100% ✅**

---

## ⭐ T06 — Testes de Borda

Casos limite do sistema.

### Soma: 7 + 7 (valor máximo)

| Campo | Valor |
|---|---|
| Entradas | A = `111` (7) · B = `111` (7) |
| Resultado esperado | 14 |
| Resultado binário | `1110` |
| Carry out | **1 (ativo)** |
| Display | ✅ 14 |

> Carry out ativado — operação no limite do somador de 3 bits.

### Comparação com igualdade (A = B)

| Campo | Valor |
|---|---|
| Entradas | A = 1 · B = 1 |
| A > B? | **NÃO** (A = B não satisfaz A > B) |
| Display | ✅ 0 |

> Comportamento correto: igualdade **não** ativa a saída.

### Complemento de `00` e `11`

| Entrada | Saída esperada | Decimal | Display | Status |
|---|---|---|---|---|
| X1=0, X0=0 | ~X1=1, ~X0=1 | 3 | 3 | ✅ |
| X1=1, X0=1 | ~X1=0, ~X0=0 | 0 | 0 | ✅ |

---

## ✅ T07 — Demonstração Completa

Fluxo completo do sistema executado em sequência:

| Passo | Ação | Comando | Resultado observado |
|---|---|---|---|
| 1 | Entrada via Serial | `00` | "Instrução 1 carregada" |
| 2 | Geração do opcode | `*` | D3=0, D2=0 emitidos |
| 3 | Seleção da operação | — | CD4028: Q0=1, Q1=0, Q2=0 |
| 4 | Entrada manual | — | Chaves: A=101, B=011 |
| 5 | Saída no display | `*` | Display exibe **8** ✅ |

---

## 📊 Resumo Geral

| Teste | Descrição | Resultado |
|---|---|---|
| T01 | Seleção de operação | ✅ Aprovado |
| T02 | Soma: 5 + 3 = 8 | ✅ Aprovado |
| T03 | Comparação A > B | ✅ Aprovado |
| T04 | Complemento de 1 | ✅ Aprovado |
| T05 | Teste exaustivo (100%) | ✅ Aprovado |
| T06 | Testes de borda | ✅ Aprovado |
| T07 | Demonstração completa | ✅ Aprovado |

> **Todos os 7 testes foram executados e aprovados com sucesso.**
