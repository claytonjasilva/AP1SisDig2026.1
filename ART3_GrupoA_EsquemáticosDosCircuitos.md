# Esquemático dos Circuitos — ULA Combinacional

> **Projeto:** Simulador Didático de CPU com ULA Combinacional  
> **Disciplina:** Sistemas Digitais — 2026.1  
> **Ferramenta:** EasyEDA (Standard)

---

## Sumário

1. [Lista de CIs e componentes](#1-lista-de-cis-e-componentes)
2. [Circuito 1 — Decodificador CD4028](#2-circuito-1--decodificador-cd4028)
3. [Circuito 2 — Somador 74LS283](#3-circuito-2--somador-74ls283)
4. [Circuito 3 — Comparador A > B](#4-circuito-3--comparador-a--b)
5. [Circuito 4 — Complemento de 1](#5-circuito-4--complemento-de-1)
6. [Entradas externas — Chaves e LEDs](#6-entradas-externas--chaves-e-leds)
7. [Conexões ao Arduino](#7-conexões-ao-arduino)
8. [Checklist da Fase 4](#8-checklist-da-fase-4)

---

## 1. Lista de CIs e Componentes

| Quantidade | Componente       | Função no projeto                        |
|:----------:|------------------|------------------------------------------|
| 1          | Arduino Mega 2560 | Controle, MUX, display                  |
| 1          | CD4028           | Decodificador de instrução 2:4           |
| 1          | 74LS283          | Somador binário de 4 bits                |
| 1          | 74HC04           | Portas NOT (comparador + complemento)    |
| 1          | 74HC08           | Portas AND (habilitação de todos os circuitos) |
| 1          | Display 7 seg.   | Saída do resultado (tipo a confirmar)    |
| 6          | Push-button      | Entradas A2A1A0, B2B1B0                  |
| 2          | Push-button      | Entradas X1, X0 (complemento)           |
| 2          | Push-button      | Entradas A, B (comparador)              |
| 10+        | LED              | Visualização de todas as entradas (F07)  |
| 10+        | Resistor 330Ω    | Limitador de corrente dos LEDs          |
| —          | Jumpers          | Conexões na protoboard                   |
| —          | Protoboard       | Montagem                                 |

---

## 2. Circuito 1 — Decodificador CD4028

### Estratégia de uso

O CD4028 é um decodificador BCD-para-decimal (1-de-10). Aterrando as entradas B2 e B3, ele passa a funcionar como um decodificador **2:4**, usando apenas B0 e B1 como entradas e Q0–Q3 como saídas.

### Conexões

| Pino CD4028 | Conectar em        | Descrição                        |
|:-----------:|--------------------|----------------------------------|
| B0          | D2 do Arduino      | Bit 0 do opcode                  |
| B1          | D3 do Arduino      | Bit 1 do opcode                  |
| B2          | GND                | Aterrado (não usado)             |
| B3          | GND                | Aterrado (não usado)             |
| Q0          | Bloco AND somador  | EN_SOMA — ativa quando D3D2=00   |
| Q1          | Bloco AND comparador | EN_COMP — ativa quando D3D2=01 |
| Q2          | Bloco AND complemento | EN_COMPL1 — ativa quando D3D2=10 |
| Q3          | NC (não conectar)  | Reserva para operação extra      |
| Q4–Q9       | GND                | Saídas não usadas, aterrar       |
| VDD         | +5V                | Alimentação                      |
| VSS         | GND                | Terra                            |

### Tabela de operação

| D3 (B1) | D2 (B0) | Saída ativa | Operação           |
|:-------:|:-------:|:-----------:|--------------------|
| 0       | 0       | Q0 = 1      | EN_SOMA (soma)     |
| 0       | 1       | Q1 = 1      | EN_COMP (comparação) |
| 1       | 0       | Q2 = 1      | EN_COMPL1 (complemento) |
| 1       | 1       | Q3 = 1      | Reserva            |

---

## 3. Circuito 2 — Somador 74LS283

### Estratégia de uso

O 74LS283 é um somador de 4 bits. Usamos apenas 3 bits (A1–A3 e B1–B3), aterrando A4 e B4. O carry-in (C0) é fixado em GND.

> **Atenção:** O 74LS283 numera suas entradas A1–A4 e B1–B4 (começando em 1). Mapeamento:
> - A1 do CI = A0 do projeto
> - A2 do CI = A1 do projeto  
> - A3 do CI = A2 do projeto
> - A4 do CI = GND (bit não usado)

### Habilitação por AND

Antes de entrar no CI, cada bit de A e B passa por uma porta AND do 74HC08, cuja segunda entrada é EN_SOMA:

```
Chave A2 ──► AND ──► pino A3 do 74LS283
             ▲
           EN_SOMA (Q0 do CD4028)

Chave A1 ──► AND ──► pino A2 do 74LS283
Chave A0 ──► AND ──► pino A1 do 74LS283
Chave B2 ──► AND ──► pino B3 do 74LS283
Chave B1 ──► AND ──► pino B2 do 74LS283
Chave B0 ──► AND ──► pino B1 do 74LS283
```

### Conexões do 74LS283

| Pino 74LS283 | Conectar em              | Descrição           |
|:------------:|--------------------------|---------------------|
| A1           | Saída AND (A0 · EN_SOMA) | Bit 0 de A          |
| A2           | Saída AND (A1 · EN_SOMA) | Bit 1 de A          |
| A3           | Saída AND (A2 · EN_SOMA) | Bit 2 de A          |
| A4           | GND                      | Não usado           |
| B1           | Saída AND (B0 · EN_SOMA) | Bit 0 de B          |
| B2           | Saída AND (B1 · EN_SOMA) | Bit 1 de B          |
| B3           | Saída AND (B2 · EN_SOMA) | Bit 2 de B          |
| B4           | GND                      | Não usado           |
| C0           | GND                      | Carry-in fixo = 0   |
| S1           | Arduino (pino de entrada) | Resultado bit 0    |
| S2           | Arduino (pino de entrada) | Resultado bit 1    |
| S3           | Arduino (pino de entrada) | Resultado bit 2    |
| C4           | Arduino (pino de entrada) | Carry out (overflow)|
| VCC          | +5V                      | Alimentação         |
| GND          | GND                      | Terra               |

---

## 4. Circuito 3 — Comparador A > B

### Lógica

```
A > B = A · NOT(B)
```

### Implementação com CIs

```
Chave B ──► NOT (74HC04) ──► AND (74HC08) ──► AND habilita ──► RESULT_COMP → Arduino
Chave A ──────────────────────────────────►
                                              ▲
                                           EN_COMP (Q1 do CD4028)
```

### Conexões

| Componente | Pino entrada 1 | Pino entrada 2 | Saída        |
|------------|----------------|----------------|--------------|
| NOT (74HC04) | Chave B      | —              | NOT(B)       |
| AND 1 (74HC08) | Chave A   | NOT(B)         | A · NOT(B)   |
| AND 2 (74HC08) | A · NOT(B) | EN_COMP       | RESULT_COMP  |

Saída `RESULT_COMP` → pino digital de entrada do Arduino.

---

## 5. Circuito 4 — Complemento de 1

### Lógica

```
Y1 = NOT(X1)
Y0 = NOT(X0)
```

### Implementação com CIs

```
Chave X1 ──► NOT (74HC04) ──► AND (74HC08) ──► Y1 → Arduino
                               ▲
                            EN_COMPL1 (Q2 do CD4028)

Chave X0 ──► NOT (74HC04) ──► AND (74HC08) ──► Y0 → Arduino
                               ▲
                            EN_COMPL1 (compartilhado)
```

### Conexões

| Componente     | Entrada 1 | Entrada 2  | Saída |
|----------------|-----------|------------|-------|
| NOT 1 (74HC04) | Chave X1  | —          | NOT(X1) |
| NOT 2 (74HC04) | Chave X0  | —          | NOT(X0) |
| AND 1 (74HC08) | NOT(X1)   | EN_COMPL1  | Y1    |
| AND 2 (74HC08) | NOT(X0)   | EN_COMPL1  | Y0    |

Saídas `Y1` e `Y0` → pinos digitais de entrada do Arduino.

---

## 6. Entradas Externas — Chaves e LEDs

Cada entrada de operando deve ter:
- 1 push-button (ou DIP switch) ligado entre +5V e o fio de entrada
- 1 resistor pull-down de 10kΩ para manter nível 0 quando não pressionado
- 1 LED em paralelo com a entrada + resistor 330Ω em série com o LED

```
+5V
 │
[push-button]
 │
 ├──── fio de entrada (vai para o AND de habilitação)
 │
 ├──── [LED] ──── [330Ω] ──── GND   (indicação visual)
 │
[10kΩ pull-down]
 │
GND
```

### Resumo de entradas

| Circuito    | Entradas       | Total de chaves |
|-------------|----------------|:---------------:|
| Somador     | A2 A1 A0 B2 B1 B0 | 6            |
| Comparador  | A, B           | 2               |
| Complemento | X1, X0         | 2               |
| **Total**   |                | **10**          |

---

## 7. Conexões ao Arduino

### Saídas do Arduino → Hardware

| Pino Arduino | Destino          | Sinal   |
|:------------:|------------------|---------|
| D2           | B0 do CD4028     | Bit 0 do opcode |
| D3           | B1 do CD4028     | Bit 1 do opcode |
| D4–D10       | Segmentos a–g do display | Codificação 7 seg. |

### Entradas do Arduino ← ULA

| Pino Arduino | Origem           | Sinal         |
|:------------:|------------------|---------------|
| A0           | S1 do 74LS283    | Soma bit 0    |
| A1           | S2 do 74LS283    | Soma bit 1    |
| A2           | S3 do 74LS283    | Soma bit 2    |
| A3           | C4 do 74LS283    | Carry out     |
| A4           | RESULT_COMP      | A > B         |
| A5           | Y1 (complemento) | ~X1           |
| A6           | Y0 (complemento) | ~X0           |

> Os pinos analógicos A0–A6 do Arduino Mega funcionam como entradas digitais quando usados com `digitalRead()`.

---

## 8. Checklist da Fase 4

### No EasyEDA

- [ ] Esquemático do CD4028 (decodificador) desenhado
- [ ] Esquemático do 74LS283 (somador) com ANDs de habilitação
- [ ] Esquemático do comparador (NOT + AND + AND_enable)
- [ ] Esquemático do complemento (2× NOT + 2× AND_enable)
- [ ] Chaves e LEDs representados em todos os circuitos
- [ ] Conexões ao Arduino indicadas com net labels
- [ ] Alimentação (+5V e GND) em todos os CIs
- [ ] Esquemático completo exportado como PNG e SVG

### No repositório

- [ ] Arquivos salvos em `/schematic/`
- [ ] README.md referencia o esquemático
- [ ] Commit: `feat: adiciona esquemático completo da ULA (Fase 4)`

---

*Documento gerado para o Trabalho AP1 — Sistemas Digitais 2026.1*
