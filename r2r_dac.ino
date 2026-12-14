// 8-bit R-2R ladder DAC
// D2 = LSB (bit 0) ... D9 = MSB (bit 7)

const bool RAMP = true;        // false = fixed value, true = 0-255 sweep
const byte FIXED_CODE = 255;   // used when RAMP is false (try 0, 64, 128, 192, 255)

void setup() {
  for (int p = 2; p <= 9; p++) pinMode(p, OUTPUT);
}

void writeDAC(byte v) {
  for (int i = 0; i < 8; i++) {
    digitalWrite(2 + i, (v >> i) & 1);
  }
}

void loop() {
  if (RAMP) {
    for (int v = 0; v < 256; v++) {
      writeDAC(v);
      delay(1);
    }
  } else {
    writeDAC(FIXED_CODE);
  }
}
