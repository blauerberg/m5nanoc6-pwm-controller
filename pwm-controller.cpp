#include <M5Unified.h>
#include <Adafruit_NeoPixel.h>

const int pwmPin = 1;      // Fan PWM output
const int rpmPin = 2;      // Fan RPM input (Tachometer)
const int ledEnPin = 19;   // LED Power Enable pin
const int ledPin = 20;     // LED Data pin
const int numLeds = 1;
const int pwmFreq = 25000;
const int pwmResolution = 8;

// Duty cycles
const uint8_t dutySteps[] = {0, 128, 160, 192, 255};
const int numSteps = sizeof(dutySteps) / sizeof(dutySteps[0]);
int currentStep = 0;

Adafruit_NeoPixel pixels(numLeds, ledPin, NEO_GRB + NEO_KHZ800);

void updateSystem(int duty) {
    ledcWrite(pwmPin, duty);

    if (duty == 0) {
        pixels.setPixelColor(0, pixels.Color(0, 0, 0));
    } else {
        uint8_t r = duty;
        uint8_t g = 255 - duty;
        pixels.setPixelColor(0, pixels.Color(r, g, 0));
    }
    pixels.show();

    Serial.printf("Current Duty: %d\n", duty);
}

void setup() {
    auto cfg = M5.config();
    M5.begin(cfg);

    // Start serial interface
    Serial.begin(115200);

    // Power on the internal RGB LED
    pinMode(ledEnPin, OUTPUT);
    digitalWrite(ledEnPin, HIGH);

    // Initialize NeoPixel
    pixels.begin();
    pixels.setBrightness(20);
    pixels.clear();
    pixels.show();

    // Configure PWM and Input pins
    ledcAttach(pwmPin, pwmFreq, pwmResolution);
    pinMode(rpmPin, INPUT_PULLUP);

    // Apply initial state
    updateSystem(dutySteps[currentStep]);
}

void loop() {
    M5.update();

    if (M5.BtnA.wasPressed()) {
        currentStep = (currentStep + 1) % numSteps;
        updateSystem(dutySteps[currentStep]);
    }

    if (Serial.available() > 0) {
        String input = Serial.readStringUntil('\n');
        int duty = input.toInt();
        
        Serial.printf("Received: %s, Parsed Duty: %d\n", input.c_str(), duty);

        if (duty >= 0 && duty <= 255) {
            updateSystem(duty);
        }
    }
}