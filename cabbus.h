#ifndef CABBUS_H
# define CABBUS_H

# include "keyCodes.h"

void cabbusAddr  (
    byte addr);

void cabbusRead  (void);

void cabbusUpdt  (
    byte keyCode,
    byte speed);

void cabbusSetup (
    byte            txEn,
    byte            led,
    HardwareSerial* cab,
    HardwareSerial* mon );

#endif
