#ifndef KEYPAD_H
# define KEYPAD_H

# include "Arduino.h"

#define ENTER   0x40
#define SEL     0x48
#define FOR     0x6A
#define REV     0x6B
#define NO_KEY  0x7f

void
keypadSetup (
    byte*           kpCols,
    unsigned int    kpColSize,
    byte*           kpRows,
    unsigned int    kpRowSize );

int
keyscan (
    byte*   row,
    byte*   col );

int
keypad (
    byte*   col,
    byte*   row );

int
keyhold (
    byte*   col,
    byte*   row,
    int     minCnt );

#endif
