# Test build only (branch Exit-test). Not for master.
EE_BIN = exit-test.elf
EE_OBJS = exit_test.o src/drivers/ps2/Reboot_ELF.o
EE_CFLAGS += -D_EE -G0 -Wall
EE_INCS += -I$(PS2SDK)/ee/include -I$(PS2SDK)/sbv/include
EE_LIBS = -lfileXio -ldebug -lc
EE_LDFLAGS += -L$(PS2SDK)/ports/lib -s

all: $(EE_BIN)

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
