#ifndef DS4PAD_H
#define DS4PAD_H

#include <libpad.h>

/* rumble wanted for the DualShock 4, sent with the next read */
extern int ds4_rumble;

void DS4_Init(void);

/* non zero while a DualShock 4 is plugged in */
int DS4_Plugged(void);

/*
 * Writing to a USB drive hangs while a DualShock 4 is in use, so between
 * these two calls saves on "mass" go to the memory card instead.
 */
void SaveGuard_Begin(void);
void SaveGuard_End(void);

/* diagnostic line shown as the title of the in-game menu */
char *DS4_StatusText(void);
char *DS4_StatusText2(void);
extern int ds4_module_id;
extern int ds4_module_res;

/*
 * Like padRead(), but player 1 also gets the DualShock 4 on USB.
 * Returns non zero when "buttons" holds usable data.
 */
int ReadPads(int port, int slot, struct padButtonStatus *buttons);

/* non zero if a DualShock 4 answered the last read */
int DS4_Connected(void);

#endif
