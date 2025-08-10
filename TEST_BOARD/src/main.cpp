#include <Arduino.h>
#include <Adafruit_ADS1X15.h>



Adafruit_ADS1115 ads;

#define RELAY_PIN 12 // Digital pin for relay control



void setup() {
  Wire.begin(2, 14);
  Serial.begin(115200); // Start serial 
  ads.setGain(GAIN_ONE);  
  pinMode(RELAY_PIN, OUTPUT); // Set relay pin as output
  digitalWrite(RELAY_PIN, LOW); // Ensure relay is OFF initially
  
  if (!ads.begin())
  {
    Serial.println("Failed to initialize ADS.");
    while (1);
  }
}
  
 
void loop() 
{

  int16_t resultI = 0;
  int16_t resultV = 0;
  float i;

  float currentSquareSum = 0; // Sum of squares of current
  float max_voltage = 0; // This variable's usage needs correction (see note below)

  const int numSamples = 200; // Number of samples to take
    // Take multiple samples to calculate the RMS voltage and current
  for (int x = 0; x < numSamples; x++) {
       resultI = ads.readADC_SingleEnded(2); // change 2,- 1 is for testing the adc read the analog and then the difference between A0,A1 from the ads1115 ADC
       resultV = ads.readADC_SingleEnded(0);  //  0 toread the analog value of the  pin A2 from the ads1115 ADC
        //Serial.print("resultV: "); Serial.println(resultV);
       i = ads.computeVolts(resultI);

      float voltage = ads.computeVolts(resultV); // This 'voltage' shadows the one in the outer scope.
        currentSquareSum += i * i; // Sum of squares of current
       
        if (voltage > max_voltage) {
            max_voltage = voltage; // Update max_voltage if the voltage is greater(this is the maximum voltage from the array)
        }
        delay(1);
    }

    float currentScalingFactor = 2.48 / 0.08; // input currentrms(from multimeter)/ outpus currentrms(from the voltage sensor)
    float voltageScalingFactor = 129; // input rms(from multimeter)/ outpus rms(from the voltage sensor)
    float Irms = sqrt(currentSquareSum / numSamples);  // the RMS current
    float Calibrated_Iac = Irms / currentScalingFactor;// calibrated RMS current
    Serial.print("calibrated_rmsCURRENT: "); Serial.println(Calibrated_Iac);

    float Vac = max_voltage; //  peak to peak voltage from sensor;
    Serial.print("Vac:"); Serial.print(Vac);
    float Vrms_calculated = Vac * 0.707; // Vrms_calculated ;
    Serial.print("voltage_rms: "); Serial.println(Vrms_calculated);     // Apply thresholds
    float calibratedVoltageRMS_final = Vrms_calculated * voltageScalingFactor;//Vrms_calibrated ; // Apply your scaling factor(0.0049) to the RMS voltage
    Serial.print(" Final calibrated voltage_rms: "); Serial.println(calibratedVoltageRMS_final);     // Apply thresholds

}




















// #include <ESP8266WiFi.h>
// #include <PubSubClient.h>
// #include <Wire.h>
// #include <Adafruit_ADS1X15.h>

// // ====== USER CONFIG ======
// // Wi-Fi
// const char* WIFI_SSID = "YOUR_WIFI_SSID";
// const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// // MQTT
// const char* MQTT_SERVER = "192.168.1.100"; // Local broker IP
// const uint16_t MQTT_PORT = 1883;
// const char* MQTT_USER = "user";   // NULL if no user/pass
// const char* MQTT_PASS = "pass";   // NULL if no password

// // Device and MQTT Topics
// const char* DEVICE_ID = "esp12f_plug01";
// const char* TELEMETRY_TOPIC   = "smartplug/esp12f_plug01/telemetry";
// const char* RELAY_CMD_TOPIC   = "smartplug/esp12f_plug01/set/relay";
// const char* RELAY_STATE_TOPIC = "smartplug/esp12f_plug01/state/relay";

// // Pins
// const uint8_t RELAY_PIN = 12; // GPIO12 for relay

// // ADS1115 channels
// #define CH_VOLT 0  // ZMPT101B
// #define CH_CURR 1  // ZMCT103

// // Calibration constants (adjust after testing)
// float V_CAL = 1.0f;   // Volts per ADC unit
// float I_CAL = 1.0f;   // Amps per ADC unit

// // Measurement settings
// const int SAMPLES = 400;
// const unsigned long PUBLISH_INTERVAL_MS = 2000UL;

// // ====== END CONFIG ======
// WiFiClient espClient;
// PubSubClient mqtt(espClient);
// Adafruit_ADS1115 ads;

// double energy_Wh = 0.0;
// unsigned long lastPublish = 0;

// void setup_wifi() {
//   WiFi.mode(WIFI_STA);
//   WiFi.begin(WIFI_SSID, WIFI_PASS);
//   Serial.print("Connecting to WiFi");
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(500);
//     Serial.print(".");
//   }
//   Serial.println("\nWiFi connected, IP: " + WiFi.localIP().toString());
// }

// void publishRelayState() {
//   String state = digitalRead(RELAY_PIN) ? "ON" : "OFF";
//   mqtt.publish(RELAY_STATE_TOPIC, state.c_str(), true);
// }

// void mqttCallback(char* topic, byte* payload, unsigned int length) {
//   String msg;
//   for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];

//   if (String(topic) == RELAY_CMD_TOPIC) {
//     if (msg.equalsIgnoreCase("ON") || msg == "1" || msg.equalsIgnoreCase("true")) {
//       digitalWrite(RELAY_PIN, HIGH);
//     } else {
//       digitalWrite(RELAY_PIN, LOW);
//     }
//     publishRelayState(); // feedback
//   }
// }

// void reconnectMQTT() {
//   while (!mqtt.connected()) {
//     if (mqtt.connect(DEVICE_ID, MQTT_USER, MQTT_PASS)) {
//       mqtt.subscribe(RELAY_CMD_TOPIC);
//       publishRelayState();
//     } else {
//       delay(2000);
//     }
//   }
// }

// void setup() {
//   Serial.begin(115200);
//   pinMode(RELAY_PIN, OUTPUT);
//   digitalWrite(RELAY_PIN, LOW);

//   setup_wifi();
//   mqtt.setServer(MQTT_SERVER, MQTT_PORT);
//   mqtt.setCallback(mqttCallback);

//   Wire.begin();
//   ads.begin();

//   lastPublish = millis();
// }

// void loop() {
//   if (!mqtt.connected()) reconnectMQTT();
//   mqtt.loop();

//   unsigned long startMs = millis();
//   double sumV = 0, sumI = 0, sumV2 = 0, sumI2 = 0, sumP = 0;
//   int count = 0;

//   for (int i = 0; i < SAMPLES; i++) {
//     int16_t rawV = ads.readADC_SingleEnded(CH_VOLT);
//     int16_t rawI = ads.readADC_SingleEnded(CH_CURR);

//     double v = rawV * V_CAL;
//     double i = rawI * I_CAL;

//     sumV += v;
//     sumI += i;
//     sumV2 += v * v;
//     sumI2 += i * i;
//     sumP  += v * i;
//     count++;

//     delayMicroseconds(1200);
//   }

//   double meanV = sumV / count;
//   double meanI = sumI / count;
//   double Vrms = sqrt(max(0.0, (sumV2 / count) - (meanV * meanV)));
//   double Irms = sqrt(max(0.0, (sumI2 / count) - (meanI * meanI)));
//   double realPower = (sumP / count) - (meanV * meanI);
//   double apparentPower = Vrms * Irms;
//   double pf = apparentPower > 0.0001 ? realPower / apparentPower : 0;

//   double elapsed_h = (millis() - lastPublish) / 3600000.0;
//   energy_Wh += realPower * elapsed_h;
//   lastPublish = millis();

//   // Build JSON payload
//   String payload = "{";
//   payload += "\"vrms\":" + String(Vrms, 2) + ",";
//   payload += "\"irms\":" + String(Irms, 3) + ",";
//   payload += "\"real_power\":" + String(realPower, 2) + ",";
//   payload += "\"apparent_power\":" + String(apparentPower, 2) + ",";
//   payload += "\"pf\":" + String(pf, 3) + ",";
//   payload += "\"energy_wh\":" + String(energy_Wh, 3);
//   payload += "}";

//   mqtt.publish(TELEMETRY_TOPIC, payload.c_str());
//   Serial.println(payload);

//   unsigned long waitMs = PUBLISH_INTERVAL_MS - (millis() - startMs);
//   if (waitMs > 0) delay(waitMs);
// }
