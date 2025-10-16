#include <Pulmonado.h>


// Patient ID used for synchronization (must be a registered ID)
const int PATIENT_ID = 1; 

// ---------------- STATE VARIABLES ----------------
int readings_counter = 0; // i in previous version
DynamicJsonDocument doc(JSON_BUFFER_SIZE);
JsonArray flowArray = doc["flow"].to<JsonArray>();
bool is_collecting = false; // Flag to control the collection state

// --- Function to send a data block to Flask ---
void sendFlowBlock(int examID) {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        // POST to /api/receive_flow/<patient_id>
        String url = "http://" + String(FLASK_HOST) + ":" + String(FLASK_PORT) + "/api/receive_flow/" + String(PATIENT_ID);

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
    readings_counter = 0;
}

// --- Function to signal the end of the session to Flask ---
void finalizeSession() {
    if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        String url = "http://" + String(FLASK_HOST) + ":" + String(FLASK_PORT) + "/api/finalize_session";
        
        http.begin(url);
        http.addHeader("Content-Type", "application/json");
        
        String payload = "{\"patient_id\": " + String(PATIENT_ID) + "}";
        int code = http.POST(payload);
        Serial.println("HTTP code POST Finalize: " + String(code));
        http.end();
    }
}


// --- Dedicated Exam Function (BLOCKING) ---
void runTest(int currentExamID, float currentLoad) {
    
    is_collecting = true; 
    
    Serial.println("--- STARTING DATA COLLECTION ---");
    Serial.println("Load: " + String(currentLoad) + ", Duration: " + String(DURATION_SECONDS) + "s");
    
    // **********************************************
    // HARDWARE ACTIVATION LOGIC HERE
    // **********************************************

    unsigned long startTime = millis();
    int total_readings_simulated = 0;

    // DATA COLLECTION LOOP: Runs until the defined duration is reached
    while (millis() - startTime < DURATION_SECONDS * 1000) {
        
        // 1. DATA COLLECTION (SIMULATION)
        // --- Replace with your actual flow sensor reading (e.g., analogRead) ---
        flowArray.add(total_readings_simulated); // Simulates flow data (using total count)
        readings_counter++;
        total_readings_simulated++;
        // ---------------------------------------

        // 2. SEND: When the block is full
        if (readings_counter >= READINGS_TO_SEND) {
            Serial.println("Sending partial block...");
            sendFlowBlock(currentExamID); 
			total_readings_simulated = 0; // Reset simulated reading counter after sending
        }
        
        delay(SAMPLE_RATE_MS); // Sampling interval
    }
    
    // 3. FINAL SEND: Send any remaining data in the buffer
    if (readings_counter > 0) {
        Serial.println("Sending final remaining block...");
        sendFlowBlock(currentExamID); 
    }
    
    // 4. SIGNAL END
    finalizeSession();
    
    // **********************************************
    // HARDWARE DEACTIVATION LOGIC HERE
    // **********************************************
    
    is_collecting = false; 
    Serial.println("--- EXAM CONCLUDED. ---");
}


void setup()
{
    Serial.begin(SERIAL_RATE); 
    WiFi.begin(WIFI_SSID, WIFI_PASS); // Uses the defined constants

    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println("\nWi-Fi connected!");
    Serial.println("ESP32 IP: " + WiFi.localIP().toString());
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
        delay(100); 
        return;
    }

    // 1. SYNCHRONIZATION: Fetch the current session state
    HTTPClient http;
    // URL: http://<FLASK_HOST>:5000/api/esp_sync/<patient_id>
    String sync_url = "http://" + String(FLASK_HOST) + ":" + String(FLASK_PORT) + "/api/esp_sync/" + String(PATIENT_ID);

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
        
        // DEBUG: Status is printed on Flask side (api.py)
        
        if (status == "INICIAR" && examID != 0) {
            // ** ACTIVE SESSION COMMAND RECEIVED **
            Serial.println("Initiate Exam command received! Exam ID: " + String(examID));
            runTest(examID, load); // <-- START BLOCKING COLLECTION
            
        } else {
            // ** IDLE / WAITING / FINALIZED **
            Serial.println("Idle mode. Awaiting command...");
            delay(3000); // Wait longer in idle mode
        }

    } else {
        Serial.println("Error GET sync: " + String(httpCode));
        http.end();
        delay(5000);
    }
}
