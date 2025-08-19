#include <LiquidCrystal.h>

// Initialize the LCD (RS, E, D4, D5, D6, D7)
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);

// Define the pin numbers for the buttons, potentiometer, and sensor
const int buttonGasoline = 6;
const int buttonDiesel = 7;
const int buttonElectric = 8;
const int potPin = A0;  // Pin connected to the potentiometer
const int tempSensorPin = A1; // Pin connected to the temperature sensor

int fuelType = 0;  // 0: None, 1: Gasoline, 2: Diesel, 3: Electric

void setup() {
  // Set up the LCD's number of columns and rows
  lcd.begin(16, 2);

  // Initialize the buttons as input with internal pull-up resistors
  pinMode(buttonGasoline, INPUT_PULLUP);
  pinMode(buttonDiesel, INPUT_PULLUP);
  pinMode(buttonElectric, INPUT_PULLUP);

  // Initialize the temperature sensor pin
  pinMode(tempSensorPin, INPUT);

  // Display initial message
  lcd.setCursor(0, 0);
  lcd.print("Select Fuel:");
}

void loop() {
  // Check if the Gasoline button is pressed
  if (digitalRead(buttonGasoline) == LOW) {
    fuelType = 1;
  }

  // Check if the Diesel button is pressed
  if (digitalRead(buttonDiesel) == LOW) {
    fuelType = 2;
  }

  // Check if the Electric button is pressed
  if (digitalRead(buttonElectric) == LOW) {
    fuelType = 3;
  }

  // Read the potentiometer value (0-1023) and map it to a distance (0-1000 km)
  int potValue = analogRead(potPin);
  float distance = map(potValue, 0, 1023, 0, 1000);  // Simulated distance in km

  // Read the temperature sensor value
  int tempValue = analogRead(tempSensorPin);
  float temperature = map(tempValue, 0, 1023, -40, 125);  // Simulate temperature range -40 to 125°C

  // Map the potentiometer value to simulate fuel efficiency (5-50 MPG)
  float fuelEfficiency = map(potValue, 0, 1023, 5, 50);

  // Calculate emissions based on fuel type, fuel efficiency, and distance
  float emissions = calculateEmissions(fuelType, fuelEfficiency, distance, temperature);

  // Display the calculated emissions
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("CO2: ");
  lcd.print(emissions);
  lcd.print(" kg");

  // Add a small delay to debounce button presses and allow sensor readings to stabilize
  delay(500);
}

// Function to calculate emissions based on fuel type, efficiency, distance, and temperature
float calculateEmissions(int fuelType, float fuelEfficiency, float distance, float temperature) {
  float emissionsFactor = 0;  // Emissions factor in kg CO2 per km

  switch (fuelType) {
    case 1:  // Gasoline
      emissionsFactor = 2.31 / fuelEfficiency;  // Approximate value (kg CO2 per liter)
      break;
    case 2:  // Diesel
      emissionsFactor = 2.68 / fuelEfficiency;  // Approximate value (kg CO2 per liter)
      break;
    case 3:  // Electric
      emissionsFactor = 0;  // Assuming zero direct emissions
      break;
    default:
      emissionsFactor = 0;
      break;
  }

  // You can modify this function to incorporate temperature or other sensor data if needed
  return emissionsFactor * distance;  // Total emissions in kg CO2
}
