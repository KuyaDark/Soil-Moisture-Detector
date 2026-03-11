#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int sensor_pin = A0;
int relay_pin = 7;

void setup(){
  
  lcd.begin(16,2);
  lcd.backlight();
  lcd.setBacklight(HIGH);

  Serial.begin(9600);
  pinMode(sensor_pin, INPUT);
  pinMode(relay_pin, OUTPUT);
}

void loop(){

  int sensor_data = analogRead(sensor_pin);

  int data_percentage = map(sensor_data, 1023, 0, 0, 100);
  moisture_percent = constrain(data_percentage, 0, 100);

  Serial.print("Soil Moisture: ");
  Serial.print(moisture_percent);
  Serial.print("%");

  lcd.clear();


  if(sensor_data > 950){

    Serial.println("No moisture, Soil is dry");
    digitalWrite(relay_pin, HIGH); 

    lcd.setCursor(0,0);
    lcd.print("Soil Moisture: ");
    lcd.print(moisture_percent)
    lcd.print("%");

    lcd.setCursor(0,1);
    lcd.print("Water Pump: ON");

  } else if(sensor_data >=400 && sensor_data <= 950){

    Serial.println("There is some moisture, Soil is medium");
    digitalWrite(relay_pin, LOW); 

    lcd.setCursor(0,0);
    lcd.print("Soil Moisture: ");
    lcd.print(moisture_percent)
    lcd.print("%");

    lcd.setCursor(0,1);
    lcd.print("Water Pump: OFF");

  } else if(sensor_data < 400){

    Serial.println(" Soil is wet");
    digitalWrite(relay_pin, LOW); 

    lcd.setCursor(0,0);
    lcd.print("Soil Moisture: ");
    lcd.print(moisture_percent)
    lcd.print("%");

    lcd.setCursor(0,1);
    lcd.print("Water Pump: OFF");
  }

  delay(200);
}

















