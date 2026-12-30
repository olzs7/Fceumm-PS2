#ifndef DS4PAD_H
#define DS4PAD_H

#include <libpad.h>

/* rumble wanted for each USB pad (player 1, 2), sent with the next read */
extern int ds4_rumble[2];

void DS4_Init(void);

/* non zero while a DualShock 4 is plugged in */
int DS4_Plugged(void);

/*
 * Writing to a USB drive hangs while a DualShock 4 is in use, so between
 * these two calls saves on "mass" go to the memory card instead.
 */
void SaveGuard_Begin(void);
void SaveGuard_End(void);

extern int ds4_module_id;
extern int ds4_module_res;

/*
 * Like padRead(), but players 1 and 2 also get a pad on USB.
 * Returns non zero when "buttons" holds usable data.
 */
int ReadPads(int port, int slot, struct padButtonStatus *buttons);

/* non zero if the USB pad of this player (0 or 1) answered the last read */
int DS4_Connected(int player);

#endif
