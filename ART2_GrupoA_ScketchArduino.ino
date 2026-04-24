// ============================================================
// Simulador Didático de CPU com ULA Combinacional
// Disciplina: Sistemas Digitais — 2026.1
// ------------------------------------------------------------
// Integrantes:
// 202402159216 Vinícius da luz TA
// 202401000711 Diego Gode Bonani TA
// 202402075365 Guilherme Resende da Rocha TA
// 202307539741 Thiago Neves Monteiro TA
// ============================================================

// ------------------------------------------------------------
// CONFIGURAÇÃO DO DISPLAY
// Mude para true se o display for ÂNODO COMUM
// Mude para false se o display for CÁTODO COMUM
// ------------------------------------------------------------
#define ANODO_COMUM true

// ------------------------------------------------------------
// PINAGEM — Saídas para o Decodificador (opcode)
// O Arduino emite D2 e D3, o CD4028 decodifica e ativa
// uma única saída HIGH (Q0, Q1 ou Q2)
// ------------------------------------------------------------
#define PIN_D2  2    // Bit 0 do opcode → pino B do CD4028
#define PIN_D3  3    // Bit 1 do opcode → pino A do CD4028

// ------------------------------------------------------------
// PINAGEM — Entradas lidas do CD4028
// O Arduino lê qual saída do decoder está HIGH
// para saber qual operação executar
//   Q0 (opcode 00) → SOMA
//   Q1 (opcode 01) → COMPARAÇÃO
//   Q2 (opcode 10) → COMPLEMENTO DE 1
// ------------------------------------------------------------
#define PIN_DECODER_Q0  11   // Saída Q0 do CD4028 → SOMA
#define PIN_DECODER_Q1  12   // Saída Q1 do CD4028 → COMPARAÇÃO
#define PIN_DECODER_Q2  13   // Saída Q2 do CD4028 → COMPLEMENTO

// ------------------------------------------------------------
// PINAGEM — Display de 7 segmentos
// ------------------------------------------------------------
#define PIN_SEG_A  4
#define PIN_SEG_B  5
#define PIN_SEG_C  6
#define PIN_SEG_D  7
#define PIN_SEG_E  8
#define PIN_SEG_F  9
#define PIN_SEG_G  10

// ------------------------------------------------------------
// PINAGEM — Entradas da ULA (resultados dos circuitos)
// ------------------------------------------------------------
#define PIN_SOMA_S0    A0   // S1 do 74LS283 — bit 0
#define PIN_SOMA_S1    A1   // S2 do 74LS283 — bit 1
#define PIN_SOMA_S2    A2   // S3 do 74LS283 — bit 2
#define PIN_SOMA_COUT  A3   // C4 do 74LS283 — carry out
#define PIN_COMP       A4   // Saída AND comparador — A > B
#define PIN_COMPL_Y1   A5   // ~X1
#define PIN_COMPL_Y0   A6   // ~X0

// ------------------------------------------------------------
// TABELA DE CODIFICAÇÃO — 7 segmentos (cátodo comum)
// Ordem dos bits no byte: a b c d e f g x
// Cátodo comum:  1 = acende, 0 = apaga
// Ânodo comum:   invertido automaticamente via ~cod
// ------------------------------------------------------------
const byte DIGITOS[16] = {
  0b11111100, // 0
  0b01100000, // 1
  0b11011010, // 2
  0b11110010, // 3
  0b01100110, // 4
  0b10110110, // 5
  0b10111110, // 6
  0b11100000, // 7
  0b11111110, // 8
  0b11110110, // 9
  0b11101110, // A
  0b00111110, // b
  0b10011100, // C
  0b01111010, // d
  0b10011110, // E
  0b10001110  // F
};

// ------------------------------------------------------------
// ESTADOS — controla o fluxo do comando '*'
// AGUARDANDO_OPCODE: próximo '*' emite o opcode
// OPCODE_EMITIDO:    próximo '*' lê o resultado
// ------------------------------------------------------------
enum Estado { AGUARDANDO_OPCODE, OPCODE_EMITIDO };

// ------------------------------------------------------------
// VARIÁVEIS GLOBAIS
// ------------------------------------------------------------
String programa[4];
int    totalOpcodes = 0;
int    opcodeAtual  = 0;
Estado estadoAtual  = AGUARDANDO_OPCODE;

// ------------------------------------------------------------
// SETUP
// ------------------------------------------------------------
void setup() {
  pinMode(PIN_D2, OUTPUT);
  pinMode(PIN_D3, OUTPUT);

  // Entradas do decoder — lê qual saída do CD4028 está HIGH
  pinMode(PIN_DECODER_Q0, INPUT);
  pinMode(PIN_DECODER_Q1, INPUT);
  pinMode(PIN_DECODER_Q2, INPUT);

  pinMode(PIN_SEG_A, OUTPUT);
  pinMode(PIN_SEG_B, OUTPUT);
  pinMode(PIN_SEG_C, OUTPUT);
  pinMode(PIN_SEG_D, OUTPUT);
  pinMode(PIN_SEG_E, OUTPUT);
  pinMode(PIN_SEG_F, OUTPUT);
  pinMode(PIN_SEG_G, OUTPUT);

  pinMode(PIN_SOMA_S0,   INPUT);
  pinMode(PIN_SOMA_S1,   INPUT);
  pinMode(PIN_SOMA_S2,   INPUT);
  pinMode(PIN_SOMA_COUT, INPUT);
  pinMode(PIN_COMP,      INPUT);
  pinMode(PIN_COMPL_Y1,  INPUT);
  pinMode(PIN_COMPL_Y0,  INPUT);

  digitalWrite(PIN_D2, LOW);
  digitalWrite(PIN_D3, LOW);
  apagarDisplay();

  Serial.begin(9600);
  imprimirBoasVindas();
}

// ------------------------------------------------------------
// LOOP PRINCIPAL
// ------------------------------------------------------------
void loop() {
  if (Serial.available() > 0) {
    String entrada = Serial.readStringUntil('\n');
    entrada.trim();

    if (entrada == "R" || entrada == "r") {
      resetar();
    }
    else if (entrada == "*") {
      processarAsterisco();
    }
    else if (entrada == "00" || entrada == "01" ||
             entrada == "10" || entrada == "11") {
      receberOpcode(entrada);
    }
    else {
      Serial.println("Comando invalido. Use: 00 | 01 | 10 | 11 | * | R");
    }
  }
}

// ------------------------------------------------------------
// PROCESSAMENTO DO COMANDO '*'
//
// Fluxo por instrução:
//   1º '*' → emite D2/D3, aguarda CD4028 ativar saída
//   2º '*' → lê qual saída do CD4028 está HIGH e executa
// ------------------------------------------------------------
void processarAsterisco() {
  if (totalOpcodes == 0) {
    Serial.println("Nenhum opcode carregado. Digite um opcode primeiro.");
    return;
  }
  if (opcodeAtual >= totalOpcodes) {
    Serial.println("Fim do programa. Envie 'R' para reiniciar.");
    return;
  }

  if (estadoAtual == AGUARDANDO_OPCODE) {

    // ── Primeiro '*': emite o opcode para o CD4028 ──
    String opcode = programa[opcodeAtual];

    Serial.println();
    Serial.print("--- Instrucao ");
    Serial.print(opcodeAtual + 1);
    Serial.print("/");
    Serial.print(totalOpcodes);
    Serial.print(" | opcode: ");
    Serial.print(opcode);
    Serial.println(" ---");

    emitirOpcode(opcode);
    imprimirOperacaoAtiva(opcode);

    Serial.println(">> Ajuste agora as chaves com os operandos.");
    Serial.println(">> Envie '*' para ler o resultado.");

    estadoAtual = OPCODE_EMITIDO;

  } else {

    // ── Segundo '*': lê qual saída do CD4028 está HIGH ──
    lerResultadoPeloDecoder();

    opcodeAtual++;
    estadoAtual = AGUARDANDO_OPCODE;

    if (opcodeAtual >= totalOpcodes) {
      Serial.println("\nFim do programa. Envie 'R' para reiniciar.");
    } else {
      Serial.print("\nProxima instrucao: opcode ");
      Serial.println(programa[opcodeAtual]);
      Serial.println("Envie '*' para emiti-la.");
    }
  }
}

// ------------------------------------------------------------
// F01 — Recebe e armazena um opcode no programa
// ------------------------------------------------------------
void receberOpcode(String opcode) {
  if (totalOpcodes >= 4) {
    Serial.println("Programa cheio (max 4 instrucoes). Envie 'R' para reiniciar.");
    return;
  }

  programa[totalOpcodes] = opcode;
  totalOpcodes++;

  Serial.print("Instrucao ");
  Serial.print(totalOpcodes);
  Serial.print(" carregada: opcode ");
  Serial.println(opcode);

  if (totalOpcodes == 1) {
    Serial.println("Envie '*' para emitir, ou adicione mais instrucoes.");
  } else {
    Serial.print(totalOpcodes);
    Serial.println(" instrucoes no programa.");
  }
}

// ------------------------------------------------------------
// F02 — Emite o opcode nos pinos D2 e D3
// ------------------------------------------------------------
void emitirOpcode(String opcode) {
  // opcode[0] = bit mais significativo → D3 → pino A do CD4028
  // opcode[1] = bit menos significativo → D2 → pino B do CD4028
  int bit1 = opcode.charAt(0) - '0'; // D3
  int bit0 = opcode.charAt(1) - '0'; // D2

  digitalWrite(PIN_D3, bit1);
  digitalWrite(PIN_D2, bit0);

  Serial.print("D3="); Serial.print(bit1);
  Serial.print(" D2="); Serial.println(bit0);
}

// ------------------------------------------------------------
// F03 — Lê qual saída do CD4028 está HIGH e executa a operação
// Substitui o lerResultado() anterior que usava a string do opcode
// Agora o hardware (CD4028) é a fonte de verdade
// ------------------------------------------------------------
void lerResultadoPeloDecoder() {
  Serial.println("Lendo decoder...");

  int q0 = digitalRead(PIN_DECODER_Q0);
  int q1 = digitalRead(PIN_DECODER_Q1);
  int q2 = digitalRead(PIN_DECODER_Q2);

  Serial.print("CD4028 | Q0="); Serial.print(q0);
  Serial.print(" Q1="); Serial.print(q1);
  Serial.print(" Q2="); Serial.println(q2);

  if (q0 == HIGH) {
    lerSoma();
  } else if (q1 == HIGH) {
    lerComparacao();
  } else if (q2 == HIGH) {
    lerComplemento();
  } else {
    // Nenhuma saída ativa — pode ser opcode 11 (reservado)
    // ou problema de conexão com o CD4028
    Serial.println("Nenhuma saida do decoder ativa. Verifique conexoes ou opcode reservado.");
    apagarDisplay();
  }
}

// ------------------------------------------------------------
// F04 — Leitura e exibição da soma binária
// ------------------------------------------------------------
void lerSoma() {
  int s0   = digitalRead(PIN_SOMA_S0);
  int s1   = digitalRead(PIN_SOMA_S1);
  int s2   = digitalRead(PIN_SOMA_S2);
  int cout = digitalRead(PIN_SOMA_COUT);

  int resultado = (cout * 8) + (s2 * 4) + (s1 * 2) + s0;

  Serial.print("SOMA | binario: ");
  Serial.print(cout); Serial.print(s2);
  Serial.print(s1);   Serial.print(s0);
  Serial.print(" | decimal: ");
  Serial.println(resultado);

  exibirNoDisplay(resultado);
}

// ------------------------------------------------------------
// F05 — Leitura e exibição da comparação A > B
// ------------------------------------------------------------
void lerComparacao() {
  int resultado = digitalRead(PIN_COMP);

  Serial.print("COMPARACAO | A > B: ");
  Serial.println(resultado ? "SIM (exibindo 1)" : "NAO (exibindo 0)");

  exibirNoDisplay(resultado);
}

// ------------------------------------------------------------
// F06 — Leitura e exibição do complemento de 1
// ------------------------------------------------------------
void lerComplemento() {
  int y1 = digitalRead(PIN_COMPL_Y1);
  int y0 = digitalRead(PIN_COMPL_Y0);

  int resultado = (y1 * 2) + y0;

  Serial.print("COMPLEMENTO | ~X1=");
  Serial.print(y1);
  Serial.print(" ~X0=");
  Serial.print(y0);
  Serial.print(" | decimal: ");
  Serial.println(resultado);

  exibirNoDisplay(resultado);
}

// ------------------------------------------------------------
// F08 — Exibição no display de 7 segmentos
// ------------------------------------------------------------
void exibirNoDisplay(int valor) {
  if (valor < 0 || valor > 15) {
    Serial.println("Valor fora do range (0-15). Display apagado.");
    apagarDisplay();
    return;
  }

  byte cod = DIGITOS[valor];
  if (ANODO_COMUM) cod = ~cod;

  // bit7=a, bit6=b, bit5=c, bit4=d, bit3=e, bit2=f, bit1=g
  digitalWrite(PIN_SEG_A, (cod >> 7) & 1);
  digitalWrite(PIN_SEG_B, (cod >> 6) & 1);
  digitalWrite(PIN_SEG_C, (cod >> 5) & 1);
  digitalWrite(PIN_SEG_D, (cod >> 4) & 1);
  digitalWrite(PIN_SEG_E, (cod >> 3) & 1);
  digitalWrite(PIN_SEG_F, (cod >> 2) & 1);
  digitalWrite(PIN_SEG_G, (cod >> 1) & 1);

  Serial.print("Display exibindo: ");
  Serial.println(valor);
}

// Apaga todos os segmentos
void apagarDisplay() {
  byte off = ANODO_COMUM ? 0xFF : 0x00;
  digitalWrite(PIN_SEG_A, (off >> 7) & 1);
  digitalWrite(PIN_SEG_B, (off >> 6) & 1);
  digitalWrite(PIN_SEG_C, (off >> 5) & 1);
  digitalWrite(PIN_SEG_D, (off >> 4) & 1);
  digitalWrite(PIN_SEG_E, (off >> 3) & 1);
  digitalWrite(PIN_SEG_F, (off >> 2) & 1);
  digitalWrite(PIN_SEG_G, (off >> 1) & 1);
}

// ------------------------------------------------------------
// Imprime a operação que será executada
// ------------------------------------------------------------
void imprimirOperacaoAtiva(String opcode) {
  Serial.print("Operacao ativa: ");
  if      (opcode == "00") Serial.println("SOMA — use chaves A2 A1 A0 e B2 B1 B0");
  else if (opcode == "01") Serial.println("COMPARACAO — use chaves A e B");
  else if (opcode == "10") Serial.println("COMPLEMENTO DE 1 — use chaves X1 e X0");
  else if (opcode == "11") Serial.println("RESERVA");
}

// ------------------------------------------------------------
// Reset completo do sistema
// ------------------------------------------------------------
void resetar() {
  totalOpcodes = 0;
  opcodeAtual  = 0;
  estadoAtual  = AGUARDANDO_OPCODE;
  for (int i = 0; i < 4; i++) programa[i] = "";

  digitalWrite(PIN_D2, LOW);
  digitalWrite(PIN_D3, LOW);
  apagarDisplay();

  Serial.println("\n=== Sistema reiniciado ===");
  imprimirBoasVindas();
}

// ------------------------------------------------------------
// Mensagem de boas-vindas / instruções de uso
// ------------------------------------------------------------
void imprimirBoasVindas() {
  Serial.println("Fluxo de uso:");
  Serial.println("  1. Digite o opcode (00 | 01 | 10 | 11) + Enter");
  Serial.println("  2. Repita para adicionar mais instrucoes (max 4)");
  Serial.println("  3. Envie '*' -> opcode emitido em D2/D3 ao CD4028");
  Serial.println("  4. Ajuste as chaves com os operandos");
  Serial.println("  5. Envie '*' -> decoder lido, resultado no display");
  Serial.println("  6. Repita passos 3-5 para a proxima instrucao");
  Serial.println("  R = reiniciar");
}
