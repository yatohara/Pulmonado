#include "sensor.h"
#include <WiFi.h>




double reading;
float real_value;


void setup()
{
	Serial.begin(SERIAL_RATE);
	pinMode(SENSOR_PIN, OUTPUT);
	pinMode(LED, OUTPUT);
	// put your setup code here, to run once:
	delay(100);
}

void loop()
{
	// put your main code here, to run repeatedly:
	reading = analogRead(SENSOR_PIN);
	real_value = 200.0f / 4095 * reading;
	Serial.printf("Sensor: %.2f | Real: %.2f\n", reading, real_value);

    if (real_value > 30.0f) {
        digitalWrite(LED, HIGH);
    } else {
        digitalWrite(LED, LOW);
    }


	delay(200);
}

