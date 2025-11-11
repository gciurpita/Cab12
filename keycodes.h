#ifndef KEYCODES_H
# define KEYCODES_H

// command masks
# define TYPE_MASK    0xC0
# define TYPE_POLL    0x80
# define TYPE_CMD     0xC0

#define ASCII_MASK    0x3F
#define BIT5          0x20
#define BIT6          0x40

// command codes
# define PR_1ST_LEFT  0xC0     // print next 8 chars 1ST line left  (addr 0x80)
# define PR_1ST_RIGHT 0xC1     // print next 8 chars 1ST line right (addr 0x88)
# define PR_2ND_LEFT  0xC2     // print next 8 chars 2ND line left  (addr 0xC0)
# define PR_2ND_RIGHT 0xC3     // print next 8 chars 2ND line right (addr 0xC8)

# define PR_3RD_LEFT  0xC4     // print next 8 chars 3RD line left  (addr 0x90)
# define PR_3RD_RIGHT 0xC5     // print next 8 chars 3RD line right (addr 0x98)
# define PR_4TH_LEFT  0xC6     // print next 8 chars 4TH line left  (addr 0xD0)
# define PR_4TH_RIGHT 0xC7     // print next 8 chars 4TH line right (addr 0xD8)

# define MOVE_CURSOR  0xC8     // 
# define PR_TTY       0xC9     // 
# define PR_TTY_NEXT  0xCA     // 
# define UPLOAD       0xCB     // 

# define PR_GRAPHIC   0xCC     // 
# define CLEAR_HOME   0xCD     // 
# define CURSOR_OFF   0xCE     // 
# define CURSOR_ON    0xCF     // 

# define DISP_RIGHT   0xD0     // 
# define HOME         0xD1     // 
# define CAB_TYPE     0xD2     // 
# define CAB_SETUP    0xD3     // 

# define LIGHT_GREEN  0xD4     // 
# define LIGHT_YELLOW 0xD5     // 
# define LIGHT_RED    0xD6     // 
# define BUZZER       0xD7     // 

# define TWO_BYTE_RES 0xD8     // 
# define RESERVED_1   0xD9     // 
# define RESERVED_2   0xDA     // 
# define FOUR_BYTE    0xDB     // 

# define RESERVED_3   0xDC     // 
//       reserved     0xDD-0xFF

// button codes
# define ENT          0x40     // Enter
# define PROGRAM      0x41     // Program Key
# define RECALL       0x42     // Recall
# define DIR          0x43     // Direction Toggle
# define CONSIST      0x44     // Setup Consist
# define ADD_LOCO     0x45     // Add Loco to Consist
# define DEL_LOCO     0x46     // Delete Loco
# define KILL_CONSIST 0x47     // Kill Consist
# define SEL          0x48     // Select Loco

# define HORN_DN      0x49     // Horn key down
# define FAS          0x4A     // step faster
# define SLO          0x4B     // 1 step slower
# define EMER_STOP    0x4C     // Emergency stop
# define BELL         0x4D     // Bell
# define SEL_ASSES    0x4E     // Select Accessory
# define EXP_KEY      0x4F     // Expansion key

# define F0           0x50     // Headlight Toggle/0
# define F1           0x51     // F1 Toggle/1
# define F2           0x52     // F2 Toggle/2
# define F3           0x53     // F3 Toggle/3
# define F4           0x54     // F4 Toggle/4
# define F5           0x55     // F5 Toggle/5
# define F6           0x56     // F6 Toggle/6
# define F7           0x57     // F7 Toggle/7

# define F8           0x58     // F8 Toggle/8
# define F9           0x59     // F9 Toggle/9
# define FAST         0x5A     // 5 steps faster
# define SLOW         0x5B     // 5 steps slower
# define MACRO        0x5C     // Macro select
# define SPD_TGL      0x5D     // 28/128 speed toggle
# define BRAKE        0x5E     // Brake
# define HORN_UP      0x5F     // Horn/Whistle key up

# define ASSGN_CAB    0x60     // Assign Cab -> loco
# define PROG_MAIN    0x61     // Program on Mainline
# define SET_CLK      0x62     // Set Clock
# define PROG_SET     0x63     // Program on Setup track
# define SET_CMD      0x64     // Setup command station
# define SET_CAB      0x65     // Setup cab
# define SET_MACRO    0x66     // Setup macros
# define SET_BRUTE    0x67     // Setup brute force consist

# define SET_ADV      0x68     // Setup advanced consist
# define TGL_LCD      0x69     // Toggle LCD between left/right half
# define FOR          0x6A     // Set direction to forward
# define REV          0x6B     // Set direction to reverse
# define SEL_SIG      0x6C     // Select Signal
# define RSVRD_01     0x6D     // reserved
# define RSVRD_02     0x6E     // reserved
# define MOMENTUM     0x6F     // Momentum

# define F10          0x70     // F10
# define F11          0x71     // F11
# define F12          0x72     // F12
# define RSVRD_03     0x73     // reserved
# define RSVRD_04     0x74     // reserved
# define RSVRD_05     0x75     // reserved
# define RSVRD_06     0x76     // reserved
# define RSVRD_07     0x77     // reserved

# define RSVRD_08     0x78     // reserved
# define RSVRD_09     0x79     // reserved
# define STICKY       0x7A     // Sticky Shift Key  (F10-F28)
# define MOM_DN       0x7B     // Alternate momentary key pressed
# define MOM_UP       0x7C     // Alternate momentary key up
# define NO_KEY_DN    0x7D     // report that no key is pressed
# define REP_LAST_LCD 0x7E     // repeat last LCD display
# define SPD_BUTTON   0x7F     // Using buttons for speed control

#endif
