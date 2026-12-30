#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <stdio.h>

#include "libpad.h"
#include "ds4pad.h"

#define DS4_RPC_ID 0x18E3D504

int ds4_rumble[2] = {0, 0};

static SifRpcClientData_t ds4_client;
static u8 ds4_buf[64] __attribute__((aligned(64)));
static u8 ds4_state[16]; /* last reply: 8 bytes per player */
static int ds4_ready = 0;
static int ds4_plugged = 0;
int ds4_module_id = 0;
int ds4_module_res = -1;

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

int DS4_Plugged(void)
{
    return ds4_plugged;
}

int DS4_Connected(int player)
{
    return ds4_state[player * 8] != 0;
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

/* asks the driver for both pads; done once a frame, when player 1 is read */
static void ds4_update(void)
{
    int i;

    ds4_buf[0] = ds4_rumble[0] ? 1 : 0;
    ds4_buf[1] = ds4_rumble[1] ? 1 : 0;
    ds4_rumble[0] = ds4_rumble[1] = 0;

    if (SifCallRpc(&ds4_client, 1, 0, ds4_buf, 2, ds4_buf, 16, NULL, NULL) < 0) {
        ds4_state[0] = ds4_state[8] = 0;
        return;
    }
    for (i = 0; i < 16; i++)
        ds4_state[i] = ds4_buf[i];
    ds4_plugged = ds4_state[6];
}

int ReadPads(int port, int slot, struct padButtonStatus *buttons)
{
    int state, ps2 = 0;
    /* port 0 and 1, or the slots of a multitap on port 0 */
    int player = port + slot;
    const u8 *s;

    state = padGetState(port, slot);
    if (state == PAD_STATE_STABLE || state == PAD_STATE_FINDCTP1)
        ps2 = padRead(port, slot, buttons);

    if (player > 1 || !ds4_ready)
        return ps2;

    if (player == 0)
        ds4_update();

    s = &ds4_state[player * 8];
    if (!s[0])
        return ps2;

    if (!ps2) {
        /* no PS2 pad: start from "nothing pressed", sticks centred */
        buttons->btns = 0xFFFF;
        buttons->mode = 0x73;
        buttons->ljoy_h = buttons->ljoy_v = 128;
        buttons->rjoy_h = buttons->rjoy_v = 128;
    }

    buttons->btns &= ~ds4_buttons(s);

    /* left stick of the USB pad, when it is moved or the PS2 pad has none */
    if ((buttons->mode >> 4) != 0x07 ||
        s[4] < 64 || s[4] > 192 || s[5] < 64 || s[5] > 192) {
        buttons->mode = 0x73;
        buttons->ljoy_h = s[4];
        buttons->ljoy_v = s[5];
    }

    return 1;
}
