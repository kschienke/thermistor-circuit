#include <EEPROM.h>


int address = 0;
byte value;


void setup() {


  Serial.begin(9600);
  while (!Serial) { }


  Serial.println("EEPROM Temperature Readout");
  Serial.println("--------------------------");
}


void loop() {


  value = EEPROM.read(address);


  // Convert byte (0–255) to voltage
  float voltage = (value / 255.0) * 5.0;


  // Convert voltage to temperature using calibration
  float temperature = (-25.0 * voltage) + 88.0;


  temperature = round(temperature * 10.0) / 10.0;


  Serial.print("Address: ");
  Serial.print(address);
  Serial.print(" | Raw Value: ");
  Serial.print(value);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 3);
  Serial.print(" V | Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");


  address++;


  if (address >= EEPROM.length()) {
    address = 0;
  }


  delay(500);
}
