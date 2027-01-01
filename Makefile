EE_BIN = build/GTs.elf
EE_OBJS = src/main.o src/game.o src/animation.o src/render.o

EE_INCS += -Iinclude -I$(PS2DEV)/gsKit/include
EE_CXXFLAGS += -fno-exceptions -fno-rtti
EE_LDFLAGS += -L$(PS2DEV)/gsKit/lib
EE_LIBS += -lpad -lgskit -ldmakit -lpacket -ldraw -lgraph -lmath3d -lm

all: $(EE_BIN)

$(EE_BIN): | build

build:
	mkdir -p build

clean:
	rm -f src/*.o
	rm -f $(EE_BIN)

.PHONY: all clean

include $(PS2SDK)/samples/Makefile.pref
include $(PS2SDK)/samples/Makefile.eeglobal
