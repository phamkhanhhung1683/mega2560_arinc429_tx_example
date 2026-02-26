#define TXA_BIT (1 << PB1) // Chân 52
#define TXB_BIT (1 << PB0) // Chân 53

// 1 00 0100000100001110101 01 00011000
// Label(8) + SDI(2) + Data(19) + SSM(2) + Parity(1)
uint32_t myArincWord1 = 0b10001000001000011101010100011000;
uint32_t myArincWord2 = 0b00001010001000011101010100011001;
uint32_t myArincWord3 = 0b10001100001000011101010100011010;
uint32_t myArincWord4 = 0b00001110001000011101010100011011;

void setup() {
  DDRB |= (1 << PB0) | (1 << PB1); // Set Output cho 52, 53
}

void sendArincWord(uint32_t val) {
  noInterrupts();
  for (uint8_t i = 0; i < 32; i++) {
    if (val & 0x01) {
      // Xuất mức Cao (Logic 1): A=5V, B=0V
      PORTB = (PORTB & ~TXB_BIT) | TXA_BIT;
    } else {
      // Xuất mức Thấp (Logic 0): A=0V, B=5V
      PORTB = (PORTB & ~TXA_BIT) | TXB_BIT;
    }
    
    __builtin_avr_delay_cycles(633); // Phase 1 (40us)

    // Về mức Null (0V)
    PORTB &= ~(TXA_BIT | TXB_BIT);
    
    __builtin_avr_delay_cycles(628); // Phase 2 (40us)
    
    val >>= 1; // Dịch sang bit tiếp theo
  }
  
  // Inter-word Gap: Nghỉ ít nhất 4 chu kỳ bit (4 * 80us = 320us)
  // 320us * 16 cycles = 5120 cycles
  __builtin_avr_delay_cycles(5120); 
  
  interrupts();
}

void loop() {
  sendArincWord(myArincWord1);
  delay(100);
  sendArincWord(myArincWord2);
  delay(100);
  sendArincWord(myArincWord3);
  delay(100);
  sendArincWord(myArincWord4);
  delay(100);
}
