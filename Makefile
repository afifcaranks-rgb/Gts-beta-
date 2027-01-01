EE_BIN = build/GTs.elf
EE_OBJS = src/main.o src/game.o
EE_INCS = -Iinclude
EE_CXXFLAGS = -O2 -G0 -Wall -Wextra -fno-exceptions -fno-rtti $(EE_INCS)
EE_LIBS = -lpad -lgskit -ldmakit -lpacket -ldraw -lgraph -lmath3d -lc

all: $(EE_BIN)

build:
	mkdir -p build

$(EE_BIN): build $(EE_OBJS)
	$(EE_CXX) $(EE_LDFLAGS) -o $@ $(EE_OBJS) $(EE_LIBS)

src/%.o: src/%.cpp
	$(EE_CXX) $(EE_CXXFLAGS) -c $< -o $@

clean:
	rm -f src/*.o
	rm -f $(EE_BIN)

.PHONY: all clean
