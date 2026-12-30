IOP_BIN = ../lib/cdvd.irx

IOP_OBJS = cdvd_iop.o imports.o
IOP_CFLAGS += -I.

all: $(IOP_BIN)

clean:
	rm -f $(IOP_BIN) $(IOP_OBJS)

# the SDK rules turn the linked file into a loadable IOP module (IRX)
include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.iopglobal
