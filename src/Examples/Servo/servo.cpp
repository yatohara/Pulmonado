#include "servo.h"

Servo meuServo; // Cria o objeto Servo

void setup() {
    meuServo.attach(SERVO_PIN); // Associa o servo ao pino escolhido
    meuServo.write(0); // Posição inicial
}

void loop() {
    // Gira de 0 a 90 graus
    for (int pos = 0; pos <= 200; pos++) {
        meuServo.write(pos);
        delay(15);
    }
    delay(1000);

	    // Gira de 90 a 0 graus
    for (int pos = 180; pos >= 0; pos--) {
        meuServo.write(pos);
        delay(15);
    }
    delay(1000);

}