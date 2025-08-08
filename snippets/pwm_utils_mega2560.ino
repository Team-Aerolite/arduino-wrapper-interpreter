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
