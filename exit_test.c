/* Test program only: checks that mc0:/BOOT/BOOT.ELF can be read, then starts
 * it with the ELF loader of the latest ps2sdk. */
#include <stdio.h>
#include <tamtypes.h>
#include <kernel.h>
#include <sifrpc.h>
#include <iopcontrol.h>
#include <loadfile.h>
#include <sbv_patches.h>
#include <elf-loader.h>
#include <debug.h>

#define TARGET "mc0:/BOOT/BOOT.ELF"

static void wait_a_while(void)
{
	volatile int i;

	for (i = 0; i < 400000000; i++) {};
}

int main(int argc, char *argv[])
{
	FILE *fp;
	long size = 0;
	int ret;

	SifInitRpc(0);
	while (!SifIopReset(NULL, 0)) {};
	while (!SifIopSync()) {};
	SifInitRpc(0);

	sbv_patch_enable_lmb();
	sbv_patch_disable_prefix_check();

	/* memory card drivers from the console ROM */
	SifLoadModule("rom0:SIO2MAN", 0, NULL);
	SifLoadModule("rom0:MCMAN", 0, NULL);
	SifLoadModule("rom0:MCSERV", 0, NULL);

	init_scr();
	scr_printf("\n\n\n   EXIT TEST 3\n");

	fp = fopen(TARGET, "rb");
	if (fp) {
		fseek(fp, 0, SEEK_END);
		size = ftell(fp);
		fclose(fp);
		scr_printf("   BOOT.ELF FOUND, size = %d bytes\n", (int)size);
	} else {
		scr_printf("   BOOT.ELF NOT FOUND\n");
	}
	wait_a_while();

	ret = LoadELFFromFile(TARGET, 0, NULL);

	scr_printf("   LOADER RETURNED %d\n", ret);
	SleepThread();
	return 0;
}
