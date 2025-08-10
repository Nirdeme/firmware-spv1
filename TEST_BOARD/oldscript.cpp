#include <Arduino.h>
#include <Adafruit_ADS1X15.h>


Adafruit_ADS1115 ads;

#define RELAY_PIN 12 // Digital pin for relay control



void setup() {
  Wire.begin(2, 14);
  Serial.begin(115200); // Start serial 
  ads.setGain(GAIN_ONE);  
  pinMode(RELAY_PIN, OUTPUT); // Set relay pin as output
  
  if (!ads.begin())
  {
    Serial.println("Failed to initialize ADS.");
    while (1);
  }

   Serial.println("ADS1115 ready.");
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
       resultI = ads.readADC_SingleEnded(2); //read the analog and then the difference between A0,A1 from the ads1115 ADC
       resultV = ads.readADC_SingleEnded(0);  // read the analog value of the  pin A2 from the ads1115 ADC
        //Serial.print("resultV: "); Serial.println(resultV);
       i = ads.computeVolts(resultI);
  

      float voltage = ads.computeVolts(resultV); // This 'voltage' shadows the one in the outer scope.
        currentSquareSum += i * i; // Sum of squares of current
       
        if (voltage > max_voltage) {
            max_voltage = voltage; // Update max_voltage if the voltage is greater(this is the maximum voltage from the array)
        }
        delay(1);
    }
 // Calculate RMS values
  // Adjust Vrms based on your voltage divider ratio
  float inputResistance = 820000.0;                     // 402K ohms
  float loadResistance = 100.0;                        // 1K ohms
  float Vac = ( max_voltage * inputResistance / loadResistance);  // Peep to peek voltage
  float Vrms = Vac * 0.707;
        Serial.print("resultI: "); Serial.println(resultI);
        Serial.print("resultv : "); Serial.println(resultV);
        
   Serial.print("Vrms: "); Serial.println(Vrms);
   delay(2000);
  // Serial.print("resultI: "); Serial.println(resultI);

  // Serial.print("V: "); Serial.println(max_voltage);
  // //Serial.print("I: "); Serial.println(i);

  // float voltageScalingFactor = 124;
  // float Vrms_calculated = max_voltage * 0.707 * voltageScalingFactor; // Vrms_calculated ;
  // Serial.print("voltage_rms: "); Serial.println(Vrms_calculated);
}

//INSTALL  knolleary/PubSubClient IN LIBSTP