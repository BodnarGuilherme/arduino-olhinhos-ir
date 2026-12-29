#include <IRremote.hpp>
#include <LiquidCrystal.h>

LiquidCrystal lcd(12, 11, 5, 4, 3, 2);  // RS, E, D4, D5, D6, D7

byte aberto[8] = {
  B00000,
  B01110,
  B11111,
  B11011,
  B11011,
  B11111,
  B01110,
  B00000
};

byte fechado[8] = {
  B00000,
  B00000,
  B00000,
  B00000,
  B11111,
  B00000,
  B00000,
  B00000
};

byte esquerda[8] = {
  B00000,
  B01110,
  B11111,
  B10111,   // pupila na esquerda
  B10111,   // pupila na esquerda
  B11111,
  B01110,
  B00000
};

byte direita[8] = {
  B00000,
  B01110,
  B11111,
  B11101,   // pupila na direita
  B11101,   // pupila na direita
  B11111,
  B01110,
  B00000
};

void olhos(byte desenho) {     // desenha os dois olhos iguais
  lcd.setCursor(6, 0);         // olho esquerdo
  lcd.write(desenho);
  lcd.setCursor(9, 0);         // olho direito
  lcd.write(desenho);
}

void setup() {
  lcd.begin(16, 2);
  lcd.createChar(0, aberto);   // guarda o desenho 0
  lcd.createChar(1, fechado);  // guarda o desenho 1
  lcd.createChar(2, esquerda);  // guarda o desenho 2
  lcd.createChar(3, direita);  // guarda o desenho 3
  IrReceiver.begin(8, ENABLE_LED_FEEDBACK);  // liga o receptor no pino 8
  olhos(0);                                  // começa de olhos abertos
}

void loop() {
  if (IrReceiver.decode()) {             // chegou alguma tecla?
    int tecla = IrReceiver.decodedIRData.command;  // guarda o número dela

    if (tecla == 8)  olhos(2);           // esquerda
    if (tecla == 90) olhos(3);           // direita
    if (tecla == 28) olhos(1);           // OK: pisca

    delay(500);                          // segura o olhar
    olhos(0);                            // volta ao normal
    IrReceiver.resume();                 // fica pronto para a próxima
  }
}