// wink led to indicate still alive

#include <Arduino.h>
#include "Led.h"

#define HB_PERIOD   1000

long msec_last  = 0;

void
heartbeat (
    int  Hb)
{
    long    msec  = millis ();
    long    delta = msec - msec_last;

    if ( (delta) > HB_PERIOD) {
        msec_last = msec;

        digitalWrite (Hb, HIGH);
    }

    else if ( (delta) > 300)
        digitalWrite (Hb, LOW);

    else if ( (delta) > 200)
        digitalWrite (Hb, HIGH);

    else if ( (delta) > 100)
        digitalWrite (Hb, LOW);
}


// ---------------------------------------------------------
// wink led off 4 time a second, pause off is specified

void
flashLed (
    int  led,
    int  pause )
{
    digitalWrite (led, LOW);
    delay (pause);
    digitalWrite (led, HIGH);
}

// -------------------------------------
// flash bits of hex value as long/short

#define LED_LONG    400
#define LED_SHORT    50
#define LED_PERIOD  700

void
flashLedHex (
    int  led,
    byte val )
{
    for (int i = 8; i > 0; i--, val <<= 1)  {
        if (val & 0x80)  {
            flashLed (led, LED_LONG);
            delay (LED_PERIOD - LED_LONG);
        }
        else  {
            flashLed (led, LED_SHORT);
            delay (LED_PERIOD - LED_SHORT);
        }
    }
}
