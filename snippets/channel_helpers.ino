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
