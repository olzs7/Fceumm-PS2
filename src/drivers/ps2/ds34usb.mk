# Builds the DualShock 3/4 USB driver (IOP module) with the standard ps2sdk
# rules, which make a real IRX. Called from the main Makefile.
IOP_BIN = ds34usb.irx
IOP_OBJS = ds34usb.o
# the import tables must stay in order
IOP_CFLAGS += -fno-toplevel-reorder
IOP_LIBS += -lgcc

all: $(IOP_BIN)

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.iopglobal
