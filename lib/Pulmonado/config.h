#ifndef _CONFIG_H_
#define _CONFIG_H_

// ---------------- CONFIGURAÇÕES GERAIS ----------------
#define SERIAL_RATE 115200


// ---------------- CONFIGURAÇÕES DO EXAME ----------------
#define JSON_BUFFER_SIZE 16384   // Suficiente para cerca de 100 leituras (ajuste se necessário)
#define READINGS_TO_SEND 500     // Número de leituras por bloco (50 leituras * 10ms = 500ms por bloco)
#define SAMPLE_RATE_MS 10       // Intervalo entre leituras (10ms = 100Hz)
#define DURATION_SECONDS 3     // Duração do exame (Deve ser maior que o do Streamlit)
#define SENSOR_THERESHOLD 0.5f // Valor mínimo do sensor para considerar fluxo válido

// ---------------- HARDWARE PINS ----------------
#define SENSOR_PIN 33           // Pino do sensor de fluxo
#define SERVO_PIN 32          // Pino do servo motor
#define LED 2 



#endif