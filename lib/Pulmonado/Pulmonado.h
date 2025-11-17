#ifndef _PULMONADO_H
#define _PULMONADO_H

#include "config.h"
#include "personal.h"
#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <ESP32Servo.h>

void finalizeSession(int patientID);
void sendFlowBlock(int examID, int patientID);
void runTest(int currentExamID, float currentLoad, int patientID, bool *is_collecting, Servo &servo);
void setServoPosition(Servo &servo, int position);
int fetchPatientID();

#endif
