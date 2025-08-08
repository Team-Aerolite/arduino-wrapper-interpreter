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