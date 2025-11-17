#include <Pulmonado.h>

// Patient ID used for synchronization (must be a registered ID)
int globalPatientID = 0; 

// ---------------- STATE VARIABLES ----------------
bool is_collecting = false; // Flag to control the collection state


// ---------------- SERVO ----------------
Servo myServo;


void setup()
{
    Serial.begin(SERIAL_RATE); 
    WiFi.begin(WIFI_SSID, WIFI_PASS); 
    pinMode(SENSOR_PIN, OUTPUT);
    myServo.attach(SERVO_PIN);


    setServoPosition(myServo, 0);

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWi-Fi connected!");
    Serial.println("ESP32 IP: " + WiFi.localIP().toString());

    while (globalPatientID == 0) {
        Serial.println("Fetching Patient ID from server...");
        globalPatientID = fetchPatientID();
        if (globalPatientID == 0) {
            Serial.println("ID not found (Server not notified). Retrying in 3s...");
            delay(3000);
        }
    }
    Serial.print("--- Successfully fetched Patient ID: ");
    Serial.println(globalPatientID);

}

void loop()
{
    if (WiFi.status() != WL_CONNECTED) {
        WiFi.reconnect();
        delay(5000);
        return;
    }

    if (is_collecting) {
        // If an exam is in progress, the main loop does nothing (runTest is blocking)
        delay(5); 
        return;
    }

    // 1. SYNCHRONIZATION: Fetch the current session state
    HTTPClient http;
    String sync_url = "http://" + String(FLASK_HOST) + ":" + String(FLASK_PORT) + "/api/esp_sync/" + String(globalPatientID);

    http.begin(sync_url);
    int httpCode = http.GET();

    if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        
        DynamicJsonDocument sync_doc(256);
        deserializeJson(sync_doc, payload);

        String status = sync_doc["status"].as<String>();
        int examID = sync_doc["exam_id"].as<int>();
        float load = sync_doc["load"].as<float>(); // Renamed variable

        http.end(); // Close the GET connection
        

        if (status == "TRIGGER_PENDENTE" && examID != 0) {
            // ** ACTIVE SESSION COMMAND RECEIVED **
            
            Serial.println("Initiate Exam command received! Exam ID: " + String(examID));
            runTest(examID, load, globalPatientID, &is_collecting, myServo); // <-- START BLOCKING COLLECTION
            
        } else {
            // ** IDLE / WAITING / FINALIZED **
            Serial.println("Idle mode. Awaiting command...");
            setServoPosition(myServo, 0); // Reset servo position on error
            delay(3000); // Wait longer in idle mode
        }


    } else {
        Serial.println("Error GET sync: " + String(httpCode));
        http.end();
        delay(5000);
    }
}
