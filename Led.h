#ifndef HEATBEAT_H
# define HEATBEAT_H

#define LedOn(led)  digitalWrite (led, LOW);
#define LedOff(led) digitalWrite (led, HIGH);

void flashLed    ( int  led, int  pause);
void flashLedN   ( int  led, int  cnt);
void flashLedHex ( int  led, byte val);
void heartbeat   ( int  led);

#endif
