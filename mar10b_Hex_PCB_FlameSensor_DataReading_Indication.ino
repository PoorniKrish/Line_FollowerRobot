// Hexagonal PCB Flame Sensor data Reading and LED indication on fire detected

const int flameSensorPin = 17;  // GPIO pin for flame sensor D0
const int ledPin = 23;          // GPIO pin for LED

void setup() {
    pinMode(flameSensorPin, INPUT);
    pinMode(ledPin, OUTPUT);
//analogReadResolution(10);   // Set resolution (9–12 bits, default is 12)
//analogSetAttenuation(ADC_11db); // Set attenuation (0–3.3V range)

    Serial.begin(115200);
}

void loop() {
    // int sensorValue = analogRead(flameSensorPin); // Read flame sensor data
    Serial.print("Flame Sensor Value: ");
    Serial.println(digitalRead(flameSensorPin));
    
    if (digitalRead(flameSensorPin)==1) { // Assuming HIGH means flame detected
        Serial.println("Flame detected! Turning LED ON.");
        digitalWrite(ledPin, HIGH);
    } else {
        digitalWrite(ledPin, LOW);
    }
    
    delay(1000); // Small delay for stability
}
