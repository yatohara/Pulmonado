#include "Pulmonado.h"

DynamicJsonDocument doc(JSON_BUFFER_SIZE);
JsonArray flowArray = doc["flow"].to<JsonArray>();


void setServoPosition(Servo &servo, int position) {

    int angled_position;
    position = constrain(position, 0, 100);

    angled_position = -1.742*position + 178; // Linear mapping from load to servo angle
    servo.write(angled_position);
    delay(300); // Aguarda o servo alcançar a posição
}


void finalizeSession(int patientID) {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        String url = "http://" + String(FLASK_HOST) + ":" + String(FLASK_PORT) + "/api/finalize_session";
        
        http.begin(url);
        http.addHeader("Content-Type", "application/json");
        
        String payload = "{\"patient_id\": " + String(patientID) + "}";
        int code = http.POST(payload);
        Serial.println("HTTP code POST Finalize: " + String(code));
        http.end();
    }
}


// --- Function to send a data block to Flask ---
void sendFlowBlock(int examID, int patientID) {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        // POST to /api/receive_flow/<patient_id>
        String url = "http://" + String(FLASK_HOST) + ":" + String(FLASK_PORT) + "/api/receive_flow/" + String(patientID);

        http.begin(url);
        http.addHeader("Content-Type", "application/json");

        doc["exam_id"] = examID; 
        
        String json;
        serializeJson(doc, json);
        
        int code = http.POST(json);
        Serial.println("HTTP code POST Flow: " + String(code) + " (" + String(flowArray.size()) + " readings)");
        http.end();
    }
    flowArray.clear(); // Clear the buffer for the next block
}


void runTest(int currentExamID, float currentLoad, int patientID, bool *is_collecting, Servo &servo) {
    
    *is_collecting = true; 
    
    Serial.println("--- STARTING DATA COLLECTION ---");
    Serial.println("Load: " + String(currentLoad) + ", Duration: " + String(DURATION_SECONDS) + "s");
    setServoPosition(servo, 0); // Ensure servo starts at 0 position
    float scale_factor = 200.0f / (4095.0f * 60.0f); // Calibration factor for flow sensor
    
    // **********************************************
    // Wait till the threshold flow is detected
    // **********************************************
    float current_flow = 0.0;

    while (current_flow < SENSOR_THERESHOLD) {
        int sensor_reading = analogRead(SENSOR_PIN);
        current_flow = scale_factor * sensor_reading; // Converte o valor

        delay(5); 
    }

    setServoPosition(servo, (int)currentLoad); // Move servo to load position
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        // Chama o endpoint para mudar o status para INICIAR
        String url = "http://" + String(FLASK_HOST) + ":" + String(FLASK_PORT) + 
                     "/api/set_status/" + String(patientID) + "/INICIAR";
        
        http.begin(url);
        int code = http.POST(""); // POST vazio para simplificar
        Serial.println("POST Status Change code: " + String(code));
        http.end();
    }


    unsigned long startTime = millis();
    int total_readings_simulated = 0;
    int readings_counter = 0;

    // DATA COLLECTION LOOP: Runs until the defined duration is reached
    while (millis() - startTime < DURATION_SECONDS * 1000) {
        
        // 1. DATA COLLECTION (SIMULATION)
        int sensor_reading = analogRead(SENSOR_PIN);
        float flow_value = scale_factor * sensor_reading; // Convert to real flow value
        flowArray.add(flow_value); // Simulates flow data (using total count)
        readings_counter++;
        total_readings_simulated++;
        // ---------------------------------------

        // 2. SEND: When the block is full
        if (readings_counter >= READINGS_TO_SEND) {
            Serial.println("Sending partial block...");
            sendFlowBlock(currentExamID, patientID); 
        }
        delay(SAMPLE_RATE_MS); // Sampling interval
    }
    
    // 3. FINAL SEND: Send any remaining data in the buffer
    if (readings_counter > 0) {
        Serial.println("Sending final remaining block...");
        sendFlowBlock(currentExamID, patientID); 
    }
    
    // 4. SIGNAL END
    setServoPosition(servo, 0); // Reset servo position
    finalizeSession(patientID);
    
    // **********************************************
    // HARDWARE DEACTIVATION LOGIC HERE
    // **********************************************
    
    *is_collecting = false; 
    Serial.println("--- EXAM CONCLUDED. ---");
}

int fetchPatientID() {
    HTTPClient http;
    // URL: http://<FLASK_HOST>:5001/api/get_last_patient_id
    String url = "http://" + String(FLASK_HOST) + ":" + String(FLASK_PORT) + "/api/get_last_patient_id";
    
    http.begin(url);
    int httpCode = http.GET();
    
    if (httpCode == HTTP_CODE_OK) {
        String payload = http.getString();
        DynamicJsonDocument sync_doc(128); // Buffer pequeno
        deserializeJson(sync_doc, payload);
        int fetchedID = sync_doc["patient_id"].as<int>();
        http.end();
        return fetchedID;
    }
    http.end();
    return 0; // Retorna 0 em caso de falha
}