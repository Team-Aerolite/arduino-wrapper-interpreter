// ----- Arduino Main Setup for file 1 -----
#define NUM_PWM_CHANNELS 9

struct PwmChannel {
  int pwmPin;
  int pwmValue;
};

PwmChannel pwmChannels[NUM_PWM_CHANNELS] = {
  {2, 64},
  {3, 128},
  {4, 192},
  {5, 100},
  {6, 150},
  {7, 200},
  {8, 50},
  {9, 180},
  {10, 220}
};

void setup() {
  for (int i = 0; i < NUM_PWM_CHANNELS; i++) {
    int pwmPin = pwmChannels[i].pwmPin;
    int pwmValue = pwmChannels[i].pwmValue;

    setupPwmPin(pwmPin);                  // Step 1: set pin as OUTPUT
    setPwmFrequencyMega(pwmPin, 0x02);    // Step 2: set frequency (~4kHz)
    writePwmValue(pwmPin, pwmValue);         // Step 3: set PWM duty
  }
}

void loop() {
  // PWM is constant; nothing to do here
}
