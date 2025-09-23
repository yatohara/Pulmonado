#include <Pulmonado.h>

// int i = 0;
// DynamicJsonDocument doc(JSON_BUFFER_SIZE);
// JsonArray fluxoArray = doc["fluxo"].to<JsonArray>();

// void setup()
// {
// 	Serial.begin(SERIAL_RATE);
// 	WiFi.begin(USER, PASSWORD);

// 	while (WiFi.status() != WL_CONNECTED)
// 	{
// 		delay(500);
// 		Serial.print(".");
// 	}
// 	Serial.println("Wi-Fi conectado!");
// }

// void loop()
// {

// 	fluxoArray.add(i);
// 	i++;

// 	// Quando o bloco estiver cheio, enviar
// 	if (i >= READINGS_TO_SEND)
// 	{
// 		if (WiFi.status() == WL_CONNECTED)
// 		{
// 			HTTPClient http;
// 			http.begin(SERVER);
// 			http.addHeader("Content-Type", "application/json");

// 			String json;
// 			serializeJson(doc, json);
// 			int code = http.POST(json);
// 			Serial.println("HTTP code: " + String(code));
// 			http.end();
// 		}
// 		fluxoArray.clear();
// 		i = 0;
// 	}
// 	delay(10);
// }

