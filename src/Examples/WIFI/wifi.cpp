#include "wifi.h"


// void setup() {
//     Serial.begin(SERIAL_RATE);
//     delay(100);

//     // Connect to WiFi
//     WiFi.begin(WIFI_SSID, WIFI_PASS);
//     Serial.print("Connecting to WiFi");
//     while (WiFi.status() != WL_CONNECTED) {
//         delay(500);
//         Serial.print(".");
//     }
//     Serial.println("\nConnected to WiFi");
//     Serial.print("IP Address: ");
//     Serial.println(WiFi.localIP());
// }

// void loop() {
//     // Check WiFi connection
//     if (WiFi.status() != WL_CONNECTED) {
//         Serial.println("WiFi disconnected, attempting to reconnect...");
//         WiFi.reconnect();
//         delay(5000);
//         return;
//     }

//     // // Make a GET request to the Flask server
//     // HTTPClient http;
//     // String url = String("http://") + FLASK_HOST + ":" + FLASK_PORT + "/data";
//     // http.begin(url);
//     // int httpResponseCode = http.GET();

//     // if (httpResponseCode > 0) {
//     //     String payload = http.getString();
//     //     Serial.println("Response:");
//     //     Serial.println(payload);
//     // } else {
//     //     Serial.print("Error on GET request: ");
//     //     Serial.println(httpResponseCode);
//     // }

//     // http.end();
//     // delay(10000); // Wait 10 seconds before next request
// }