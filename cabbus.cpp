// cabbus inteface
//     check for, read byte from CabBus
//
//      pin 1   wh  power to track
//      pin 2   bk  Ground
//      pin 3   rd  -RS-485
//      pin 4   gn  +RS-485
//      pin 5   ye  +12 volts
//      pin 6   bu  power to track
//
//                         _________
//  RXD1(19)/  RD   <---- |o        | ---- V+
//  D12 --+--  RE_N ----> |         | ---- B(-) Red
//        |--  TE   <---> | MAX-485 | ---- A(+) Green
//  TXD1(18)/  TD   ----> |_________| ---- Gnd

//  - cmd-station expects 2/5 byte response
//  - cab should initially send refresh LCD, 0x7e, and
//        no speed, 0x7f, commands
//  - response to cab type, 0xd2, cab 'a' cab w/ LCD, 'b' w/o LCD
//  - send without delay (e.g. prints)

#include <Arduino.h>
#include "cabbus.h"

#define TYPE_MASK       0xC0
#define TYPE_POLL       0x80
#define TYPE_CMD        0xC0

#define CAB_TYPE_LCD    'a'
#define CAB_TYPE_NO_LCD 'b'

#define DEBUG

byte cabId      = 0;
byte cabKeyCode = NO_KEY_DN;
byte cabSpeed   = SPD_BUTTON;

byte txEnPin    = 0;
byte ledPin     = 0;

HardwareSerial* cabSerial = NULL;
HardwareSerial* monSerial = NULL;

// -------------------------------------
void cabbusSetup (
    byte            txEn,
    byte            led,
    HardwareSerial* cab,
    HardwareSerial* mon )
{
    txEnPin     = txEn;
    ledPin      = led;
    cabSerial   = cab;
    monSerial   = mon;

    pinMode (txEnPin, OUTPUT);
    pinMode (ledPin,  OUTPUT);

    digitalWrite (txEnPin, LOW);

    cabSerial->begin(9600);
}

// -----------------------------------------------------------------------------
void cabbusAddr (
    byte addr )
{
    cabId = TYPE_POLL + (addr & (~TYPE_MASK));
}

// -------------------------------------
void cabbusUpdt (
    byte keyCode,
    byte speed )
{
    if (NO_KEY_DN != keyCode)
    {
        cabKeyCode = keyCode;
    }
    cabSpeed   = speed;
}

// -------------------------------------
void
out (
    byte  vec [],
    int   nByte )
{
    int  n;

    digitalWrite (txEnPin, HIGH);
    delay (1);

    for (n = 0; n < nByte; n++)
    {
        cabSerial->write (vec [n]);
        if (NULL != monSerial)
        {
            if (NO_KEY_DN != vec [0])  {   // ignore
                monSerial->print   ("out: ");
                monSerial->println (vec [n], HEX);
            }
        }
    }

    cabSerial->flush ();
    digitalWrite (txEnPin, LOW);

}

// -------------------------------------
void
busOutput (
    byte  c,
    byte  speed )
{
    byte   vec [2];

    vec [0] = c;
    vec [1] = speed;
    out (vec, 2);
}


// -------------------------------------
byte
busInput ()
{
    byte c  = (byte) NULL;
    if (cabSerial->available()) {
        c = cabSerial->read ();
    }

    return c;
}

// -------------------------------------

void
decode (
    byte  c)
{
    static int  cnt      = 0;
    byte        vec [5];

    if (cnt)  {
        cnt--;
        return;
    }

    switch (c) {
        case 0xc0:
        case 0xc1:
        case 0xc2:
        case 0xc3:
        case 0xc4:
        case 0xc5:
        case 0xc6:
        case 0xc7:
            cnt = 8;
            break;

        case CURSOR_OFF:         // turn LED off
            digitalWrite (ledPin, HIGH);
            break;

        case CURSOR_ON:          // turn LED on
            digitalWrite (ledPin, LOW);
            break;

        case 0xd8:
            cnt = 2;
            break;

        case 0xdb:
            cnt = 5;
            break;

        case CAB_TYPE:
            vec [0] = CAB_TYPE_NO_LCD;
            out (vec, 1);
            break;

        default:
            break;
    }
}

// -------------------------------------

void
cabbusRead (void)
{
    static byte poll = 0;
    byte        c;

    if ((byte) NULL == (c = busInput()))
        return;

#ifdef DEBUG
    if (NULL != monSerial)
    {
        if (TYPE_POLL != (TYPE_MASK & c))  {    // ignore polls
            monSerial->print   ("cabbusRead: ");
            monSerial->println (c, HEX);
        }
    }
#endif

    if (TYPE_POLL == (c & TYPE_MASK))  {
        if (cabId == c)  {
            if (cabKeyCode)  {
                busOutput (cabKeyCode, cabSpeed);
                cabKeyCode = NO_KEY_DN;
            }
            poll = 1;
        }
        else
        {
            poll = 0;
        }
    }

    // only accept commands after being polled
    else if (poll && TYPE_CMD == (c & TYPE_MASK))  {
        decode (c);
        if (NULL != monSerial)
        {
            monSerial->print   ("cabbusRead: ");
            monSerial->println (c, HEX);
        }
    }
}
