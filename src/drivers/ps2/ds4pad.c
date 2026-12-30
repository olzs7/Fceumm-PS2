#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <stdio.h>

#include "libpad.h"
#include "ds4pad.h"

#define DS4_RPC_ID 0x18E3D504

int ds4_rumble = 0;

static SifRpcClientData_t ds4_client;
static u8 ds4_buf[64] __attribute__((aligned(64)));
static int ds4_ready = 0;
static int ds4_connected = 0;
static u8 ds4_diag[16];
static char ds4_text[64];
int ds4_module_id = 0;
int ds4_module_res = -1;

char *DS4_StatusText2(void)
{
    static char text[64];

    sprintf(text, "I%02X R%d C%d  O%02X R%d C%d  ID%d",
            ds4_diag[8], (ds4_diag[10] << 8) | ds4_diag[11], ds4_diag[12],
            ds4_diag[9], (ds4_diag[13] << 8) | ds4_diag[14], ds4_diag[15],
            ds4_diag[7]);
    return text;
}

char *DS4_StatusText(void)
{
    sprintf(ds4_text, "L%d,%d B%d N%d %02X%02X:%02X%02X S%d E%d",
            ds4_module_id, ds4_module_res, ds4_ready, ds4_diag[0],
            ds4_diag[1], ds4_diag[2], ds4_diag[3], ds4_diag[4],
            ds4_diag[5], ds4_diag[6]);
    return ds4_text;
}

void DS4_Init(void)
{
    int tries;

    ds4_client.server = NULL;

    /* limited number of tries: never hang the emulator at start up */
    for (tries = 0; tries < 100; tries++) {
        if (SifBindRpc(&ds4_client, DS4_RPC_ID, 0) < 0)
            return;
        if (ds4_client.server != NULL) {
            ds4_ready = 1;
            return;
        }
        nopdelay();
        nopdelay();
        nopdelay();
        nopdelay();
    }
}

static void ds4_command(int number)
{
    if (!ds4_ready)
        return;
    ds4_buf[0] = 0;
    SifCallRpc(&ds4_client, number, 0, ds4_buf, 1, ds4_buf, 24, NULL, NULL);
}

void DS4_Pause(void)
{
    ds4_command(2);
}

void DS4_Resume(void)
{
    ds4_command(3);
}

int DS4_Connected(void)
{
    return ds4_connected;
}

/* converts a DS4 state to the PS2 pad bits (1 = pressed) */
static u16 ds4_buttons(const u8 *s)
{
    static const u16 dpad[9] = {
        PAD_UP, PAD_UP | PAD_RIGHT, PAD_RIGHT, PAD_RIGHT | PAD_DOWN,
        PAD_DOWN, PAD_DOWN | PAD_LEFT, PAD_LEFT, PAD_LEFT | PAD_UP, 0};
    u16 b = 0;
    int hat = s[1] & 0x0F;

    if (hat <= 8)
        b |= dpad[hat];

    if (s[1] & 0x10) b |= PAD_SQUARE;
    if (s[1] & 0x20) b |= PAD_CROSS;
    if (s[1] & 0x40) b |= PAD_CIRCLE;
    if (s[1] & 0x80) b |= PAD_TRIANGLE;

    if (s[2] & 0x01) b |= PAD_L1;
    if (s[2] & 0x02) b |= PAD_R1;
    if (s[2] & 0x04) b |= PAD_L2;
    if (s[2] & 0x08) b |= PAD_R2;
    if (s[2] & 0x10) b |= PAD_SELECT; /* SHARE */
    if (s[2] & 0x20) b |= PAD_START;  /* OPTIONS */
    if (s[2] & 0x40) b |= PAD_L3;
    if (s[2] & 0x80) b |= PAD_R3;

    /* touch pad click works as SELECT too */
    if (s[3] & 0x02) b |= PAD_SELECT;

    return b;
}

int ReadPads(int port, int slot, struct padButtonStatus *buttons)
{
    int state, ps2 = 0;

    state = padGetState(port, slot);
    if (state == PAD_STATE_STABLE || state == PAD_STATE_FINDCTP1)
        ps2 = padRead(port, slot, buttons);

    if (port != 0 || slot != 0 || !ds4_ready)
        return ps2;

    ds4_buf[0] = ds4_rumble ? 1 : 0;
    ds4_rumble = 0;

    ds4_connected = 0;
    if (SifCallRpc(&ds4_client, 1, 0, ds4_buf, 1, ds4_buf, 24, NULL, NULL) < 0)
        return ps2;
    {
        int i;
        for (i = 0; i < 16; i++)
            ds4_diag[i] = ds4_buf[8 + i];
    }
    if (!ds4_buf[0])
        return ps2;
    ds4_connected = 1;

    if (!ps2) {
        /* no PS2 pad: start from "nothing pressed", sticks centred */
        buttons->btns = 0xFFFF;
        buttons->mode = 0x73;
        buttons->ljoy_h = buttons->ljoy_v = 128;
        buttons->rjoy_h = buttons->rjoy_v = 128;
    }

    buttons->btns &= ~ds4_buttons(ds4_buf);

    /* left stick of the DS4, when it is moved or the PS2 pad has none */
    if ((buttons->mode >> 4) != 0x07 ||
        ds4_buf[4] < 64 || ds4_buf[4] > 192 || ds4_buf[5] < 64 || ds4_buf[5] > 192) {
        buttons->mode = 0x73;
        buttons->ljoy_h = ds4_buf[4];
        buttons->ljoy_v = ds4_buf[5];
    }

    return 1;
}
