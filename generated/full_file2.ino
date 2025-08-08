
// ----- ARDUINO MAIN for file 2-----
#define NUM_PWM_CHANNELS 9

struct AnalogChannel {
  int pwmPin;
  int adcPin;
  int pwmValue;
  int adcValue;
};

// Define all 9 channels
AnalogChannel pwmChannels[NUM_PWM_CHANNELS] = {
  {2, A0, 50, 0},
  {3, A1, 75, 0},
  {4, A2, 100, 0},
  {5, A3, 125, 0},
  {6, A4, 150, 0},
  {7, A5, 175, 0},
  {8, A6, 200, 0},
  {9, A7, 225, 0},
  {10, A8, 255, 0}
};


void setup() {
  Serial.begin(115200);
  for (int i = 0; i < NUM_PWM_CHANNELS; i++) {
    int pwmPin = pwmChannels[i].pwmPin;
    int pwmValue = pwmChannels[i].pwmValue;

    setupPwmPin(pwmPin);                     // Step 1: set pin as OUTPUT
    setPwmFrequencyMega(pwmPin, 0x02);          // Step 2: set frequency (~4kHz)
    writePwmValue(pwmPin, pwmValue);  
  }       // Step 3: set PWM duty
}

void loop() {
  readAdcInputs(pwmChannels, NUM_PWM_CHANNELS);
  printAdcValues(pwmChannels, NUM_PWM_CHANNELS);
  delay(100);
}

// ===== Wrapper-Injected Implementations =====

// === Injected by Wrapper Interpreter: Channel Helpers ===

void readAdcInputs(AnalogChannel* channels, int num) {
  for (int i = 0; i < num; ++i) {
    channels[i].adcValue = analogRead(channels[i].adcPin);
  }
}

void printAdcValues(AnalogChannel* channels, int num) {
  for (int i = 0; i < num; ++i) {
    Serial.print("CH"); Serial.print(i);
    Serial.print(" pwm="); Serial.print(channels[i].pwmValue);
    Serial.print(" adc="); Serial.print(channels[i].adcValue);
    if (i < num-1) Serial.print(" | ");
  }
  Serial.println();
}


// === Injected by Wrapper Interpreter: Mega2560 PWM Utilities ===

void setTimerPrescalerForPin(uint8_t pin, uint8_t prescalerCode) {
  switch (pin) {
    case 2: case 3: case 5:      TCCR3B = (TCCR3B & 0b11111000) | (prescalerCode); break;
    case 6: case 7: case 8:      TCCR4B = (TCCR4B & 0b11111000) | (prescalerCode); break;
    case 9: case 10:             TCCR2B = (TCCR2B & 0b11111000) | (prescalerCode); break;
    case 11: case 12:            TCCR1B = (TCCR1B & 0b11111000) | (prescalerCode); break;
    case 4: case 13:             TCCR0B = (TCCR0B & 0b11111000) | (prescalerCode); break;
    case 44: case 45: case 46:   TCCR5B = (TCCR5B & 0b11111000) | (prescalerCode); break;
    default: break;
  }
}

void setupPwmPin(int pin) { pinMode(pin, OUTPUT); }

void setPwmFrequencyMega(int pin, uint8_t prescalerCode) { setTimerPrescalerForPin((uint8_t)pin, prescalerCode); }

void writePwmValue(int pin, int value) {
  if (value < 0) value = 0;
  if (value > 255) value = 255;
  analogWrite(pin, value);
}

