// Initialize pins
const int rockerSwitchPin = 2;
const int relayPin = 6;
const int ledPin = 13;
const int thermistorPin = A0;


// Set temperature threshold
const float TEMP_THRESHOLD = 37.0;


#include <SoftwareSerial.h>
#include <EEPROM.h>
#include <math.h>


// Software serial pins
const int softwareTx = 8;
const int softwareRx = 7;


SoftwareSerial s7s(softwareRx, softwareTx);


int addr = 0;
byte value;


void setup() {


  pinMode(rockerSwitchPin, INPUT);
  pinMode(relayPin, OUTPUT);
  pinMode(ledPin, OUTPUT);


  Serial.begin(9600);
  while (!Serial) { }


  s7s.begin(9600);


 
  // -------- CLEAR EEPROM --------
  Serial.println("Clearing EEPROM...");


  for (int i = 0; i < EEPROM.length(); i++) {


    EEPROM.update(i, 0);
  }


  Serial.println("EEPROM successfully cleared.");
  Serial.print("EEPROM length (bytes): ");
  Serial.println(EEPROM.length());


 


  // -------- Display Startup --------
  clearDisplay();
  s7s.print("-HI-");
  setDecimals(0b111111);


  setBrightness(0);
  delay(1000);
  setBrightness(127);
  delay(1000);
  setBrightness(255);
  delay(1000);


  clearDisplay();
}


void loop() {


  int rockerState = digitalRead(rockerSwitchPin);


  if (rockerState == HIGH) {


    int adcValue = analogRead(thermistorPin);
    float voltage = adcValue * (5.0 / 1023.0);
    // float resistance = 10000.0 * ((3.3 / voltage) - 1.0);
    float temperature = (-(log(voltage / 5.9253)) / 0.022);
   


    char tempString[6];
    dtostrf(temperature, 4, 1, tempString);


    Serial.print("Temperature: ");
    Serial.println(temperature);


    clearDisplay();
    s7s.print("dEGC");
    setDecimals(0b0100000);
    delay(500);


    clearDisplay();
    s7s.print(tempString);
    setDecimals(0b0000010);
    delay(500);


    if (temperature < TEMP_THRESHOLD) {
      digitalWrite(relayPin, HIGH);
      digitalWrite(ledPin, HIGH);
    }
    else {
      digitalWrite(relayPin, LOW);
      digitalWrite(ledPin, LOW);
    }


    int val = analogRead(0) / 4;
    EEPROM.write(addr, val);


    addr = addr + 1;
    if (addr == EEPROM.length()) {
      addr = 0;
    }
  }
  else {
    digitalWrite(relayPin, LOW);
    digitalWrite(ledPin, LOW);
  }


  delay(500);
}


// -------- Display Functions --------


void clearDisplay() {
  s7s.write(0x76);
}


void setBrightness(byte value) {
  s7s.write(0x7A);
  s7s.write(value);
}


void setDecimals(byte decimals) {
  s7s.write(0x77);
  s7s.write(decimals);
}


