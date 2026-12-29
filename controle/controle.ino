#include <IRremote.hpp>                  // comandos prontos do receptor

void setup() {
  Serial.begin(9600);                    // conversa com o PC
  IrReceiver.begin(8, ENABLE_LED_FEEDBACK);  // receptor no pino 8
}

void loop() {
  if (IrReceiver.decode()) {             // chegou alguma tecla?
    Serial.println(IrReceiver.decodedIRData.command);  // mostra o número dela
    IrReceiver.resume();                 // fica pronto para a próxima
  }
}