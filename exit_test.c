/* Test program only: starts mc0:/BOOT/BOOT.ELF right away, using the same
 * embedded loader and the same build tools as the emulator. */
#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <iopcontrol.h>
#include <loadfile.h>
#include <debug.h>

extern void RunLoaderElf(char *filename, char *party);

int main(int argc, char *argv[])
{
	volatile int i;

	SifInitRpc(0);
	while (!SifIopReset(NULL, 0)) {};
	while (!SifIopSync()) {};
	SifInitRpc(0);

	/* memory card drivers from the console ROM */
	SifLoadModule("rom0:SIO2MAN", 0, NULL);
	SifLoadModule("rom0:MCMAN", 0, NULL);
	SifLoadModule("rom0:MCSERV", 0, NULL);

	init_scr();
	scr_printf("\n\n\n   EXIT TEST: starting mc0:/BOOT/BOOT.ELF\n");
	for (i = 0; i < 100000000; i++) {};

	RunLoaderElf("mc0:/BOOT/BOOT.ELF", "");

	scr_printf("   RunLoaderElf returned\n");
	SleepThread();
	return 0;
}
