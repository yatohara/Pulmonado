#include "servo.h"

Servo meuServo; // Cria o objeto Servo

void setup() {
    meuServo.attach(SERVO_PIN); // Associa o servo ao pino escolhido
}

void loop() {
    meuServo.write(0); // Define a posição do servo para 0 graus
    delay(2000);
    
    meuServo.write(180); // Define a posição do servo para 90 graus
    delay(2000);

}