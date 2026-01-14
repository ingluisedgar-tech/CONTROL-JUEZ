#include <IRremote.hpp>

#define PIN_IR 2

#define LED_READY 8
#define LED_GO    9

// Estados
#define EST_RESET 0
#define EST_READY 1
#define EST_GO    2

// Códigos del Control Juez
#define IR_READY 0x5448BF41
#define IR_GO    0xA8895765
#define IR_RESET 0x8570FF64

int estado = EST_RESET;

void setup() {
  pinMode(LED_READY, OUTPUT);
  pinMode(LED_GO, OUTPUT);

  digitalWrite(LED_READY, LOW);
  digitalWrite(LED_GO, LOW);

  IrReceiver.begin(PIN_IR, ENABLE_LED_FEEDBACK);
}

void loop() {

  if (IrReceiver.decode()) {

    uint32_t codigo = IrReceiver.decodedIRData.decodedRawData;

    // Interpretación real del control juez
    if (codigo == IR_READY) {
      estado = EST_READY;
    }
    else if (codigo == IR_GO) {
      estado = EST_GO;
    }
    else if (codigo == IR_RESET) {
      estado = EST_RESET;
    }

    IrReceiver.resume();
  }

  // Salidas según estado SUMO
  if (estado == EST_RESET) {
    digitalWrite(LED_READY, LOW);
    digitalWrite(LED_GO, LOW);
  }
  else if (estado == EST_READY) {
    digitalWrite(LED_READY, HIGH);
    digitalWrite(LED_GO, LOW);
  }
  else if (estado == EST_GO) {
    digitalWrite(LED_READY, LOW);
    digitalWrite(LED_GO, HIGH);
  }
}

