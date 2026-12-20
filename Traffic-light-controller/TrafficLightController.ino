/*
 * Project 4: Multi-Lane Traffic Light Controller (finite state machine + hardware timer)
 * Board : Arduino UNO (works in Wokwi: add 6 LEDs with 220 ohm resistors)
 * Lane A: Red D2, Yellow D3, Green D4      Lane B: Red D5, Yellow D6, Green D7
 *
 * Timing comes from Timer1 in CTC mode: a hardware timer interrupt fires once per second.
 * The main loop runs the state machine and counts those seconds, so it never blocks on delay().
 */
const uint8_t A_R = 2, A_Y = 3, A_G = 4, B_R = 5, B_Y = 6, B_G = 7;

enum State { A_GREEN, A_YELLOW, B_GREEN, B_YELLOW };
const uint8_t DURATION_S[] = { 8, 3, 8, 3 };      // seconds spent in each state

volatile bool tick = false;                       // set by the timer ISR every second
State state = A_GREEN;
uint8_t secondsLeft = DURATION_S[A_GREEN];

ISR(TIMER1_COMPA_vect) { tick = true; }

void setupTimer1()
{
  noInterrupts();
  TCCR1A = 0;
  TCCR1B = (1 << WGM12) | (1 << CS12) | (1 << CS10);   // CTC mode, prescaler 1024
  OCR1A  = 15624;                                      // 16 MHz / 1024 / 15625 = 1 Hz
  TIMSK1 = (1 << OCIE1A);                              // enable compare match interrupt
  interrupts();
}

void setLights(bool ar, bool ay, bool ag, bool br, bool by, bool bg)
{
  digitalWrite(A_R, ar); digitalWrite(A_Y, ay); digitalWrite(A_G, ag);
  digitalWrite(B_R, br); digitalWrite(B_Y, by); digitalWrite(B_G, bg);
}

void applyState()
{
  switch (state) {
    case A_GREEN:  setLights(0, 0, 1, 1, 0, 0); break;   // A go,   B stop
    case A_YELLOW: setLights(0, 1, 0, 1, 0, 0); break;   // A slow, B stop
    case B_GREEN:  setLights(1, 0, 0, 0, 0, 1); break;   // A stop, B go
    case B_YELLOW: setLights(1, 0, 0, 0, 1, 0); break;   // A stop, B slow
  }
}

void setup()
{
  for (uint8_t p = 2; p <= 7; p++) pinMode(p, OUTPUT);
  applyState();
  setupTimer1();
}

void loop()
{
  if (tick) {                                  // one second has passed
    tick = false;
    if (--secondsLeft == 0) {
      state = (State)((state + 1) % 4);        // next state, wraps around
      secondsLeft = DURATION_S[state];
      applyState();
    }
  }
}
