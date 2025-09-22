// ---------------- Global variables ----------------                  // [Reference: Creating Variables → int/const]
int sensor_pin = A0;                                                  // [Reference: Reading Data → analogRead(A0-A5)]
int first_led_pin = 2;                                                // [Reference: Creating Variables]
int min_pressure = 0;                                                 // [Reference: Creating Variables]
int max_pressure = 500;                                               // [Reference: Reading Data → scaling sensor values]
const int num_leds = 14;                                              // [Reference: Creating Variables → const int]

// Array to store LED pin numbers                                      // [Reference: Creating Variables (arrays)]
int led_pins[num_leds];

void setup() {                                                        // [Reference: Basic Structure → setup()]
  Serial.begin(9600);                                                 // [Reference: Displaying Current Data → Serial.begin()]

  // Initialize all LED pins as outputs
  for (int i = 0; i < num_leds; i++) {                                // [Reference: Custom Functions / loops]
    led_pins[i] = first_led_pin + i;                                  // assign pin numbers to array
    pinMode(led_pins[i], OUTPUT);                                     // [Reference: Turning LED ON/OFF → pinMode(..., OUTPUT)]
  }
}

void loop() {                                                         // [Reference: Basic Structure → loop()]
  int sensor_value = analogRead(sensor_pin);                          // [Reference: Reading Data from Pressure Sensors → analogRead()]

  // Map sensor value (0–500) to number of LEDs to light (0–14)
  int leds_to_light = map(sensor_value, min_pressure, max_pressure,   // [Reference: Scaling Input Data → map()]
                          0, num_leds);

  // Constrain value so it never exceeds array bounds
  leds_to_light = constrain(leds_to_light, 0, num_leds);              // [Reference: Scaling Input Data → constrain()]

  // Step 1: Turn OFF all LEDs
  for (int i = 0; i < num_leds; i++) {                                // [Reference: Turning LED ON/OFF → digitalWrite()]
    digitalWrite(led_pins[i], LOW);                                   // [Reference: digitalWrite(..., LOW)]
  }

  // Step 2: Sequentially turn ON LEDs
  for (int i = 0; i < leds_to_light; i++) {                          
    digitalWrite(led_pins[i], HIGH);                                  // [Reference: digitalWrite(..., HIGH)]
    delay(200);                                                       // [Reference: Timing → delay()]
  }

  // Step 3: Sequentially turn OFF LEDs in reverse order
  for (int i = leds_to_light - 1; i >= 0; i--) {                      
    digitalWrite(led_pins[i], LOW);                                   // [Reference: digitalWrite(..., LOW)]
    delay(200);                                                       // [Reference: Timing → delay()]
  }

  // Step 4: Print sensor reading and LED count for debugging
  Serial.print("Sensor value: ");                                     // [Reference: Displaying Current Data → Serial.print()]
  Serial.print(sensor_value);                                         // [Reference: Serial.print()]
  Serial.print(" | LEDs lit: ");                                      // [Reference: Serial.print()]
  Serial.println(leds_to_light);                                      // [Reference: Serial.println()]
}
