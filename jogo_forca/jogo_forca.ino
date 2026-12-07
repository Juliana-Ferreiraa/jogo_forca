#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Endereco I2C comum: 0x27 (ou 0x3F em alguns modulos), 16 colunas, 2 linhas
LiquidCrystal_I2C lcd(0x27, 16, 2);

const int BTN_ESQ = 22;
const int BTN_DIR = 23;
const int BTN_OK  = 24;
const int PINO_BUZZER = 25;

struct PalavraDica {
  const char* palavra;
  const char* dica;
};

// Palavras sem acento e ate 10 letras para caber bem no LCD 16x2
const PalavraDica bancoPalavras[] = {
  // Animais
  {"CACHORRO", "ANIMAL"},
  {"ELEFANTE", "ANIMAL"},
  {"TARTARUGA", "ANIMAL"},
  {"CORUJA", "ANIMAL"},
  {"GOLFINHO", "ANIMAL"},

  // Objetos
  {"MARTELO", "OBJETO"},
  {"TESOURA", "OBJETO"},
  {"MOCHILA", "OBJETO"},
  {"CADEADO", "OBJETO"},
  {"LANTERNA", "OBJETO"},

  // Frutas
  {"BANANA", "FRUTA"},
  {"MORANGO", "FRUTA"},
  {"ABACAXI", "FRUTA"},
  {"MELANCIA", "FRUTA"},
  {"LARANJA", "FRUTA"},

  // Verduras
  {"ALFACE", "VERDURA"},
  {"ESPINAFRE", "VERDURA"},
  {"COUVE", "VERDURA"},
  {"RUCULA", "VERDURA"},
  {"AGRIAO", "VERDURA"},

  // Legumes
  {"CENOURA", "LEGUME"},
  {"BATATA", "LEGUME"},
  {"TOMATE", "LEGUME"},
  {"PEPINO", "LEGUME"},
  {"ABOBRINHA", "LEGUME"}
};

const int TOTAL_PALAVRAS = sizeof(bancoPalavras) / sizeof(bancoPalavras[0]);

String palavraSecreta;
String dicaAtual;
bool revelada[16];
int vidas;
int idxLetra = 0; // 0 = A ... 25 = Z

void somAcertoLetra() {
  tone(PINO_BUZZER, 880, 90);
  delay(100);
  tone(PINO_BUZZER, 1175, 120);
  delay(130);
  noTone(PINO_BUZZER);
}

void somErroLetra() {
  tone(PINO_BUZZER, 260, 140);
  delay(150);
  tone(PINO_BUZZER, 170, 220);
  delay(230);
  noTone(PINO_BUZZER);
}

void somVitoria() {
  int notas[] = {523, 659, 784, 1046};
  int duracoes[] = {120, 120, 120, 280};
  for (int i = 0; i < 4; i++) {
    tone(PINO_BUZZER, notas[i], duracoes[i]);
    delay(duracoes[i] + 30);
  }
  noTone(PINO_BUZZER);
}

void somDerrota() {
  int notas[] = {392, 330, 262, 196};
  int duracoes[] = {150, 150, 150, 320};
  for (int i = 0; i < 4; i++) {
    tone(PINO_BUZZER, notas[i], duracoes[i]);
    delay(duracoes[i] + 35);
  }
  noTone(PINO_BUZZER);
}

void sortearPalavra() {
  int idx = random(TOTAL_PALAVRAS);
  palavraSecreta = String(bancoPalavras[idx].palavra);
  dicaAtual = String(bancoPalavras[idx].dica);

  for (int i = 0; i < 16; i++) revelada[i] = false;
  vidas = 6;
  idxLetra = 0;
}

bool venceu() {
  for (int i = 0; i < (int)palavraSecreta.length(); i++) {
    if (!revelada[i]) return false;
  }
  return true;
}

void desenharTela() {
  lcd.clear();

  // Linha 0: DICA + Vidas
  lcd.setCursor(0, 0);
  lcd.print(dicaAtual);
  lcd.setCursor(12, 0);
  lcd.print("V:");
  lcd.print(vidas);

  // Linha 1: Palavra oculta + letra selecionada
  lcd.setCursor(0, 1);
  for (int i = 0; i < (int)palavraSecreta.length(); i++) {
    if (revelada[i]) {
      lcd.print(palavraSecreta[i]);
    } else {
      lcd.print('_');
    }
    lcd.print(' ');
  }

  char letraAtual = 'A' + idxLetra;
  lcd.setCursor(13, 1);
  lcd.print('[');
  lcd.print(letraAtual);
  lcd.print(']');
}

void chutarLetra() {
  char chute = 'A' + idxLetra;
  bool acertou = false;

  for (int i = 0; i < (int)palavraSecreta.length(); i++) {
    if (palavraSecreta[i] == chute) {
      revelada[i] = true;
      acertou = true;
    }
  }

  if (acertou) {
    somAcertoLetra();
  } else {
    vidas--;
    somErroLetra();
  }

  if (venceu()) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("VOCE ACERTOU!");
    lcd.setCursor(0, 1);
    lcd.print(palavraSecreta);
    somVitoria();
    delay(1500);
    sortearPalavra();
  } else if (vidas <= 0) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("FIM DE JOGO!");
    lcd.setCursor(0, 1);
    lcd.print("Era: ");
    lcd.print(palavraSecreta);
    somDerrota();
    delay(1500);
    sortearPalavra();
  }

  desenharTela();
}

bool botaoPressionado(int pino) {
  if (digitalRead(pino) == LOW) {
    delay(180); // debounce simples
    while (digitalRead(pino) == LOW) {}
    return true;
  }
  return false;
}

void setup() {
  pinMode(BTN_ESQ, INPUT_PULLUP);
  pinMode(BTN_DIR, INPUT_PULLUP);
  pinMode(BTN_OK, INPUT_PULLUP);
  pinMode(PINO_BUZZER, OUTPUT);

  lcd.init();
  lcd.backlight();
  randomSeed(analogRead(A1));

  sortearPalavra();
  desenharTela();
}

void loop() {
  if (botaoPressionado(BTN_ESQ)) {
    idxLetra = (idxLetra - 1 + 26) % 26;
    desenharTela();
  }

  if (botaoPressionado(BTN_DIR)) {
    idxLetra = (idxLetra + 1) % 26;
    desenharTela();
  }

  if (botaoPressionado(BTN_OK)) {
    chutarLetra();
  }
}