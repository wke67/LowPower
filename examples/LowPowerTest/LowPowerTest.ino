/*
 * LowPower Test
 */

#undef Serial
#define Serial Serial0

#include <LowPower.h>

#define  LPCLOCK LOWPOWER_INT
LowPowerClass LP(LPCLOCK);

void setup() {
  Serial.swap(0);         // switch to pins PA0, PA1
  Serial.begin(115200);
  Serial.print("start");

// RTC Timing on PIN PA7
  RTC.PITCTRLA = RTC_PITEN_bm;                    //set up PIT 1kHz
  #ifdef ARDUINO_avrdd
  EVSYS.CHANNEL0 = EVSYS_CHANNEL0_RTC_PIT_DIV1024_gc;
  #else
  RTC.PITEVGENCTRLA = RTC_EVGEN0SEL_DIV1024_gc;
  #if defined(ARDUINO_avrdu)
  EVSYS.CHANNEL0 = EVSYS_CHANNEL_RTC_EVGEN0_gc;
  #else
  EVSYS.CHANNEL0 = EVSYS_CHANNEL_RTC_PITEV0_gc;
  #endif
  #endif
  PORTMUX.EVSYSROUTEA = 1;                        //route to PA7
  EVSYS.USEREVSYSEVOUTA = EVSYS_USER_CHANNEL0_gc;

// Pin PA6
  pinMode(PIN_PA6, OUTPUT);

#ifdef MILLIS_USE_TIMERRTC
  Serial.printf("MILLIS_USE_TIMERRTC MCLKSTATUS = 0x%2.2x\n", LP.status() );
#else
  if (LP.status() != LPCLOCK) {
    Serial.printf("something went wrong: clock status %2.2x != %2.2x\n", LP.status(), LPCLOCK);
  }
  Serial.printf("start: clock status %2.2x\n", LP.status());
#endif
  while (LP.millis() < 3) ;    // wait for Clock startup
  LP.set_millis(100);
  Serial.printf("time: %ld  MCLKSTATUS 0x%2.2x\n", LP.millis(), LP.status());
  Serial.flush();
  LP.restart_millis();
  Serial.printf("time: %ld\n", LP.millis());
  Serial.flush();     // flush Serial before sleep()
}

void loop() {
  LP.sleep(124);      // compensate printf execution time
  PORTA.IN |= 0x40;
  for( uint8_t i=0; i<7; i++ ) {
    LP.sleep(125);
    PORTA.IN |= 0x40;
  }
  Serial.printf("time: %ld\n", LP.millis());
  Serial.flush();
}
