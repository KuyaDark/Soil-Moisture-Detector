
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

int sensor_pin = A0;
int relay_pin = 7;

void setup() {
  Serial.begin(9600);
  pinMode(sensor_pin, INPUT);
  pinMode(relay_pin, OUTPUT);

  lcd.init();

  lcd.backlight();


  digitalWrite(relay_pin, HIGH);
  Serial.println("System Initialized: Soil Monitoring Active");
}

void loop() {
  int sensor_data = analogRead(sensor_pin);


int data_percentage = map(sensor_data, 1020, 330, 0, 100);
  int moisture_percent = constrain(data_percentage, 0, 100);

  
  Serial.print("Moisture: ");
  Serial.print(moisture_percent);
  Serial.print("%");

  
  lcd.clear();


  if (sensor_data > 925) {

    Serial.println(" -> Status: DRY (Pump ON)");
    digitalWrite(relay_pin, LOW);

    lcd.setCursor(0, 0);
    lcd.print("Soil Dry: ");
    lcd.print(moisture_percent);
    lcd.print("%");

    lcd.setCursor(0, 1);
    lcd.print("Water Pump: ON ");

  } else if (sensor_data >= 600 && sensor_data <= 925) {

    Serial.println(" -> Status: MEDIUM (Pump OFF)");
    digitalWrite(relay_pin, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("Soil Med: ");
    lcd.print(moisture_percent);
    lcd.print("%");

    lcd.setCursor(0, 1);
    lcd.print("Water Pump: OFF");

  } else {
  
    Serial.println(" -> Status: WET (Pump OFF)");
    digitalWrite(relay_pin, HIGH);

    lcd.setCursor(0, 0);
    lcd.print("Soil Wet: ");
    lcd.print(moisture_percent);
    lcd.print("%");

    lcd.setCursor(0, 1);
    lcd.print("Water Pump: OFF");
  }

  delay(1000);
}
