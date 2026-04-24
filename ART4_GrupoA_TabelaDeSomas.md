# Tabela de Somas — Números de 3 bits (resultado ≤ 9)

Todas as combinações de soma entre dois números de 3 bits cujo resultado é menor ou igual a 9.

| A (decimal) | B (decimal) | A (binário) | B (binário) | Resultado (decimal) | Resultado (binário) |
|:-----------:|:-----------:|:-----------:|:-----------:|:-------------------:|:-------------------:|
| 0 | 0 | 000 | 000 | 0 | 0000 |
| 0 | 1 | 000 | 001 | 1 | 0001 |
| 0 | 2 | 000 | 010 | 2 | 0010 |
| 0 | 3 | 000 | 011 | 3 | 0011 |
| 0 | 4 | 000 | 100 | 4 | 0100 |
| 0 | 5 | 000 | 101 | 5 | 0101 |
| 0 | 6 | 000 | 110 | 6 | 0110 |
| 0 | 7 | 000 | 111 | 7 | 0111 |
| 1 | 1 | 001 | 001 | 2 | 0010 |
| 1 | 2 | 001 | 010 | 3 | 0011 |
| 1 | 3 | 001 | 011 | 4 | 0100 |
| 1 | 4 | 001 | 100 | 5 | 0101 |
| 1 | 5 | 001 | 101 | 6 | 0110 |
| 1 | 6 | 001 | 110 | 7 | 0111 |
| 1 | 7 | 001 | 111 | 8 | 1000 |
| 2 | 2 | 010 | 010 | 4 | 0100 |
| 2 | 3 | 010 | 011 | 5 | 0101 |
| 2 | 4 | 010 | 100 | 6 | 0110 |
| 2 | 5 | 010 | 101 | 7 | 0111 |
| 2 | 6 | 010 | 110 | 8 | 1000 |
| 2 | 7 | 010 | 111 | 9 | 1001 |
| 3 | 3 | 011 | 011 | 6 | 0110 |
| 3 | 4 | 011 | 100 | 7 | 0111 |
| 3 | 5 | 011 | 101 | 8 | 1000 |
| 3 | 6 | 011 | 110 | 9 | 1001 |
| 4 | 4 | 100 | 100 | 8 | 1000 |
| 4 | 5 | 100 | 101 | 9 | 1001 |

> Total: **27 combinações** únicas com resultado entre 0 e 9.  
> Qualquer soma a partir de 4+6=10 ultrapassa o limite de 9.

## Observações

- Entradas A e B são números de **3 bits** (0 a 7)
- Resultados cabem em **4 bits** (0 a 15), mas aqui limitados a 9
- Limite de 9 é relevante para exibição em **display de 7 segmentos** no formato decimal (BCD)
- O somador utilizado no projeto é o **74LS283** (4 bits)
