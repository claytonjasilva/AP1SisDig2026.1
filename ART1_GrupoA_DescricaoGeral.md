# AP1_Sistemas_Digitais

> **Projeto:** Simulador Didático de CPU com ULA Combinacional  
> **Disciplina:** Sistemas Digitais — 2026.1  
> **Ferramenta de esquemático:** EasyEDA (Standard)

---

## Sumário

1. [Decodificador de Instruções (2:4)](#1-decodificador-de-instruções-24)
2. [Somador Binário (3 bits)](#2-somador-binário-3-bits)
3. [Comparador Lógico (A > B)](#3-comparador-lógico-a--b)
4. [Complemento de 1 (2 bits)](#4-complemento-de-1-2-bits)
5. [Diagrama de Blocos do Sistema](#5-diagrama-de-blocos-do-sistema)

---

## 1. Decodificador de Instruções (2:4)

### Descrição

O decodificador recebe os 2 bits de opcode emitidos pelo Arduino (pinos D3 e D2) e ativa **exatamente uma** das saídas de enable, habilitando o circuito correspondente na ULA.

### Tabela Verdade

| D3 | D2 | EN\_SOMA | EN\_COMP | EN\_COMPL1 | EN\_EXTRA | Operação selecionada |
|:--:|:--:|:-------:|:-------:|:---------:|:--------:|----------------------|
| 0  | 0  |    1    |    0    |     0     |    0     | Soma binária         |
| 0  | 1  |    0    |    1    |     0     |    0     | Comparação A > B     |
| 1  | 0  |    0    |    0    |     1     |    0     | Complemento de 1     |
| 1  | 1  |    0    |    0    |     0     |    1     | Reserva (extra)      |

### Expressões Booleanas

```
EN_SOMA   = NOT(D3) · NOT(D2)
EN_COMP   = NOT(D3) · D2
EN_COMPL1 = D3 · NOT(D2)
EN_EXTRA  = D3 · D2
```

### Forma Minimizada

As expressões já estão na forma mínima — cada saída é um único minterm de 2 variáveis, não havendo simplificação possível além da forma canônica de produto.

### Implementação com Portas Lógicas

| Saída      | Portas necessárias                          |
|------------|---------------------------------------------|
| EN\_SOMA   | NOT(D3), NOT(D2) → AND de 2 entradas        |
| EN\_COMP   | NOT(D3) → AND com D2                        |
| EN\_COMPL1 | NOT(D2) → AND com D3                        |
| EN\_EXTRA  | AND de D3 e D2 diretamente                  |

> **Nota:** Pode-se utilizar o CI decodificador 74HC139 (2 decodificadores 2:4 em um único encapsulamento) no lugar das portas individuais.

---

## 2. Somador Binário (3 bits)

### Descrição

Realiza a soma binária entre dois operandos de 3 bits (A = A2 A1 A0 e B = B2 B1 B0), com propagação de carry. Implementado com um **Half Adder** (bit 0) encadeado com dois **Full Adders** (bits 1 e 2).

---

### 2.1 Half Adder — Bit 0

#### Tabela Verdade

| A0 | B0 | S0 | C0 |
|:--:|:--:|:--:|:--:|
| 0  | 0  | 0  | 0  |
| 0  | 1  | 1  | 0  |
| 1  | 0  | 1  | 0  |
| 1  | 1  | 0  | 1  |

#### Expressões Booleanas

```
S0 = A0 ⊕ B0         (porta XOR)
C0 = A0 · B0          (porta AND)
```

#### Forma Minimizada

```
S0 = A0 ⊕ B0          (já mínima — XOR não simplifica por Karnaugh)
C0 = A0 · B0           (já mínima)
```

---

### 2.2 Full Adder — Bits 1 e 2

#### Tabela Verdade

| A | B | Cin | S | Cout |
|:-:|:-:|:---:|:-:|:----:|
| 0 | 0 |  0  | 0 |  0   |
| 0 | 0 |  1  | 1 |  0   |
| 0 | 1 |  0  | 1 |  0   |
| 0 | 1 |  1  | 0 |  1   |
| 1 | 0 |  0  | 1 |  0   |
| 1 | 0 |  1  | 0 |  1   |
| 1 | 1 |  0  | 0 |  1   |
| 1 | 1 |  1  | 1 |  1   |

#### Expressões Booleanas

```
S    = A ⊕ B ⊕ Cin
Cout = (A · B) + (Cin · (A ⊕ B))
```

#### Forma Minimizada (Cout via Mapa de Karnaugh)

Mapa de Karnaugh para Cout (3 variáveis: A, B, Cin):

```
         Cin=0   Cin=1
A=0 B=0 |  0   |  0  |
A=0 B=1 |  0   |  1  |
A=1 B=1 |  1   |  1  |
A=1 B=0 |  0   |  1  |
```

Grupos identificados:
- Grupo 1: A=1, B=1 (Cin=0 e Cin=1) → **A · B**
- Grupo 2: B=1, Cin=1 (A=0 e A=1) → **B · Cin**
- Grupo 3: A=1, Cin=1 (B=0 e B=1) → **A · Cin**

```
Cout (minimizado) = A·B + A·Cin + B·Cin
```

---

### 2.3 Encadeamento — Somador 3 bits

```
Bit 0:  Half Adder  (A0, B0)         → S0, C0
Bit 1:  Full Adder  (A1, B1, C0)     → S1, C1
Bit 2:  Full Adder  (A2, B2, C1)     → S2, Cout
```

**Resultado final:** S2 S1 S0 (3 bits) + Cout (carry de overflow).

**Faixa de valores:**  
- Mínimo: 0 + 0 = 0 (000)  
- Máximo: 7 + 7 = 14 (1110) — carry ativo

### Habilitação pelo Decodificador

Cada entrada de A e B é habilitada por uma porta AND cuja segunda entrada é **EN\_SOMA**:

```
A0_efetivo = A0 · EN_SOMA
B0_efetivo = B0 · EN_SOMA
(idem para A1, B1, A2, B2)
```

> **Alternativa:** Usar o CI somador de 4 bits **74LS283** que já implementa o encadeamento de carry internamente.

---

## 3. Comparador Lógico (A > B)

### Descrição

Compara dois operandos de 1 bit (A e B) e produz saída 1 quando A é estritamente maior que B.

### Tabela Verdade

| A | B | A > B | Observação |
|:-:|:-:|:-----:|------------|
| 0 | 0 |   0   | Iguais     |
| 0 | 1 |   0   | B maior    |
| 1 | 0 |   1   | A maior ✓  |
| 1 | 1 |   0   | Iguais     |

### Mapa de Karnaugh

```
        B=0   B=1
A=0  |   0  |  0  |
A=1  |   1  |  0  |
```

Único minterm: A=1, B=0 → célula isolada, sem agrupamento possível.

### Expressão Booleana

```
A > B = A · NOT(B)
```

### Forma Minimizada

```
A > B = A · NOT(B)     (já mínima — único minterm, sem redução possível)
```

### Implementação

```
1 porta NOT  (entrada: B)
1 porta AND  (entradas: A e NOT(B))
```

### Habilitação pelo Decodificador

```
Saida_comp = (A · NOT(B)) · EN_COMP
```

### Comportamento no Display

| Condição | Exibe no display |
|----------|-----------------|
| A > B = 1 | Valor de A      |
| A > B = 0 | Valor de B      |

---

## 4. Complemento de 1 (2 bits)

### Descrição

Inverte bit a bit o operando de 2 bits (X1 X0), produzindo o complemento de 1 (NOT bit a bit).

### Tabela Verdade

| X1 | X0 | Y1 = ~X1 | Y0 = ~X0 | Decimal entrada | Decimal saída |
|:--:|:--:|:--------:|:--------:|:---------------:|:-------------:|
|  0 |  0 |    1     |    1     |        0        |       3       |
|  0 |  1 |    1     |    0     |        1        |       2       |
|  1 |  0 |    0     |    1     |        2        |       1       |
|  1 |  1 |    0     |    0     |        3        |       0       |

### Expressões Booleanas

```
Y1 = NOT(X1)
Y0 = NOT(X0)
```

### Forma Minimizada

```
Y1 = NOT(X1)    (já mínima — função de 1 variável)
Y0 = NOT(X0)    (já mínima — função de 1 variável)
```

### Implementação

```
2 portas NOT independentes (uma por bit de entrada)
```

> **CI sugerido:** 74HC04 (hex inversor — 6 portas NOT em um único encapsulamento).

### Habilitação pelo Decodificador

```
Y1_efetivo = NOT(X1) · EN_COMPL1
Y0_efetivo = NOT(X0) · EN_COMPL1
```

### Verificação dos Casos de Borda (Teste T06)

| Entrada | Binário | Saída esperada | Binário saída |
|---------|---------|----------------|---------------|
| 00      | 0       | 11             | 3             |
| 11      | 3       | 00             | 0             |

---

## 5. Diagrama de Blocos do Sistema

<img width="709" height="545" alt="Diagrama de blocos" src="https://github.com/user-attachments/assets/235b084d-6566-4ee5-bbdc-61e3b7be43d0" />


### Sinais e Barramentos

| Sinal       | Origem           | Destino             | Descrição                          |
|-------------|------------------|---------------------|------------------------------------|
| D2, D3      | Arduino          | Decodificador + MUX | Opcode de 2 bits                   |
| EN\_SOMA    | Decodificador    | Somador             | Habilita circuito de soma          |
| EN\_COMP    | Decodificador    | Comparador          | Habilita circuito de comparação    |
| EN\_COMPL1  | Decodificador    | Complemento         | Habilita circuito de complemento   |
| A, B, X     | Chaves externas  | ULA                 | Operandos (entrada manual)         |
| Resultado   | ULA              | Arduino (MUX)       | Saída das operações                |
| Seg. a–g    | Arduino          | Display 7 segmentos | Codificação do resultado           |

## 6. Diagrama do EasyEDA

<img width="1600" height="1059" alt="Diagrama easyEDA" src="https://github.com/user-attachments/assets/639e18b1-7247-441f-a90d-94b2173fd873" />

## 8. Video de funcionamento

[Vídeo de funcionamento](https://drive.google.com/file/d/16-Rjp--tQdJr1zI2EVVTSFQ4EOB-eMq-/view?usp=sharing)


---
## 8. Lista de Componentes — Simulador Didático de CPU com ULA Combinacional

## Circuitos Integrados

| Qtd | Componente | Função no projeto |
|:---:|------------|-------------------|
| 1 | Arduino Mega 2560 (ATmega2560) | Unidade de controle, MUX e acionamento do display |
| 1 | CD4028BE | Decodificador de instrução 2:4 (opcode → enable) |
| 1 | SN74LS283NG4 | Somador binário de 4 bits |
| 1 | SN74HC04N | 6× NOT disponíveis — 2 usadas (~X1 e ~X0 no complemento) |
| 1 | 74HC08N | Portas AND — habilitação dos circuitos da ULA |
| 1 | HS-5101BS | Display de 7 segmentos (cátodo comum) |

> **Portas NOT utilizadas do SN74HC04N:**
> - NOT 1 (pinos 1A → 1Y): inversão de X1 → ~X1
> - NOT 2 (pinos 2A → 2Y): inversão de X0 → ~X0
> - Portas 3A–6A: não utilizadas (pinos deixados em NC)

---

## Componentes Passivos

| Qtd | Componente | Valor | Função |
|:---:|------------|:-----:|--------|
| 10 | Resistor | 300Ω | LEDs das entradas do somador (6), comparador (2) e complemento (2) |
| 4  | Resistor | 300Ω | LEDs das saídas do CD4028 (EN_SOMA, EN_COMP, EN_COMPL1, EN_EXTRA) |
| 7  | Resistor | 300Ω | Segmentos a–g do display HS-5101BS |

**Total: 21 resistores de 300Ω**

---

## Componentes de Entrada

| Qtd | Componente | Função |
|:---:|------------|--------|
| 6 | Push-button | Entradas do somador |
| 2 | Push-button | Entradas do comparador |
| 2 | Push-button | Entradas do complemento |

**Total: 10 push-buttons**

---

## LEDs

| Qtd | Cor sugerida | Função |
|:---:|:------------:|--------|
| 6 | Verde | Entradas do somador (A2 A1 A0 B2 B1 B0) |
| 2 | Azul | Entradas do comparador (A, B) |
| 2 | Amarelo | Entradas do complemento (X1, X0) |
| 4 | Vermelho | Saídas do decodificador (EN_SOMA, EN_COMP, EN_COMPL1, EN_EXTRA) |

**Total: 14 LEDs**

---

## Infraestrutura

| Qtd | Componente |
|:---:|------------|
| 1 | Protoboard 830 pontos (ou maior) |
| 1 | Cabo USB tipo B para Arduino Mega |

---

## Referências de CIs Utilizados

| Função            | CI sugerido  | Datasheet                          |
|-------------------|--------------|------------------------------------|
| Porta AND         | 74HC08N      | Philips 74HC08N                    |
| Porta NOT         | SN74HC04     | Philips SN74HC04                   |
| Porta XOR         | —            | (implementada com AND/OR/NOT)      |
| Somador 4 bits    | 74LS283      | National 74LS283                   |
| Decodificador 2:4 | 74HC139      |(alternativa ao decodificador manual)|
| Codif. BCD-7seg   | CD4511       | Texas CD4511                       |


## Observações e Aprendizados

Tivemos dificuldades ao montar o projeto inicialmente por uma falha conceitual que haviamos cometido, envisionamos que o decoder deveria diretamente habilitar o funcionamento dos modulos individuais da ULA, conectando uma saida do decoder em um pino vcc de alimentação do somador por exemplo depois descubrimos que essa maneira de montar era incorreta pois a voltagem fornecida na saída do decoder não era estável suficiente para fazer a alimentação da porta lógica. Dessa maneira decidimos passar as saídas do decoder para pinos de entrada do arduino e utilizando programação decidir qual módulo da ULA terá seu resultado lido pelo arduino.
