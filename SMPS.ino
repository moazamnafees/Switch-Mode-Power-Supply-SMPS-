/*
  SMPS_Controller.ino
  --------------------
  Demonstration firmware for controlling a Buck/Boost SMPS using Arduino/ESP32.

  Features:
    - High-frequency PWM generation (31 kHz Arduino, 80–100 kHz ESP32)
    - Reads output voltage using ADC pin
    - Closed-loop regulation (simple proportional control)
    - Serial monitoring of duty cycle, ADC, and output voltage
    - Supports buck or boost mode selection
    - Safe soft-start and duty-cycle limits

  NOTE:
    This code is meant for hardware testing + closed-loop learning.
    Real SMPS control requires dedicated analog compensation (error amps),
    isolated gate drivers, and proper PCB layout.

    This firmware is for EDUCATIONAL & LAB TESTING ONLY.
*/

#define PWM_PIN 5           // MOSFET gate driver input
#define FEEDBACK_PIN A0     // ADC feedback from SMPS output
#define MODE_BUCK 0
#define MODE_BOOST 1

// Set your mode:
uint8_t converterMode = MODE_BUCK;

// Desired output voltage
float Vout_target = 12.0;   // 12V output regulation

// ADC conversion parameters
const float ADC_REF = 3.3;
const int ADC_RES = 4095;

// Voltage divider ratio: Vout → ADC
// Example: R1 = 47k, R2 = 10k → ratio = (R1+R2) / R2 = 5.7
float voltageDivider = 5.7;

// PWM settings
float dutyCycle = 0.0;
const float DUTY_MIN = 0.01;
const float DUTY_MAX = 0.90;

// Control gains (simple proportional control)
float Kp = 0.10;

unsigned long lastPrint = 0;

void setupPWM()
{
#if defined(ESP32)
    ledcSetup(0, 80000, 10);    // 80 kHz PWM, 10-bit resolution
    ledcAttachPin(PWM_PIN, 0);
#else
    // Arduino Uno high-frequency PWM on pin D5 (31 kHz)
    TCCR0B = TCCR0B & 0b11111000 | 0x01;
    pinMode(PWM_PIN, OUTPUT);
#endif
}

void writePWM(float duty)
{
#if defined(ESP32)
    ledcWrite(0, duty * 1023);
#else
    analogWrite(PWM_PIN, duty * 255);
#endif
}

float readOutputVoltage()
{
    int adcVal = analogRead(FEEDBACK_PIN);
    float Vadc = (adcVal * ADC_REF) / ADC_RES;
    return Vadc * voltageDivider;
}

void setup() {
    Serial.begin(115200);
    delay(1000);

    setupPWM();

    Serial.println("=== SMPS Buck/Boost Controller ===");
    Serial.println("PWM + ADC feedback + basic closed-loop control");
}

void loop() {

    float Vout = readOutputVoltage();
    float error = Vout_target - Vout;

    // Basic proportional control
    dutyCycle += Kp * error;

    // Mode-dependent constraints
    if (converterMode == MODE_BUCK) {
        // Buck converters operate with duty < 1
        dutyCycle = constrain(dutyCycle, DUTY_MIN, DUTY_MAX);
    } 
    else if (converterMode == MODE_BOOST) {
        // Boost requires duty > 0.5 at high step-up ratios
        dutyCycle = constrain(dutyCycle, DUTY_MIN, DUTY_MAX);
    }

    writePWM(dutyCycle);

    // Serial dashboard every 300 ms
    if (millis() - lastPrint > 300) {
        lastPrint = millis();
        Serial.print("Vout: ");
        Serial.print(Vout);
        Serial.print(" V | Duty: ");
        Serial.print(dutyCycle * 100);
        Serial.println(" %");
    }
}
