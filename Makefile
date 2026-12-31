PS4SDK ?= /opt/openorbis/ps4sdk
CC := $(PS4SDK)/bin/orbis-clang
LD := $(PS4SDK)/bin/orbis-ld

TARGET := eboot.elf
OBJS := main.o
CFLAGS := -O2 -Wall
LDFLAGS := -L$(PS4SDK)/lib -lc

all: $(TARGET)

%.o: %.cpp
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET): $(OBJS)
	$(LD) $(LDFLAGS) $(OBJS) -o $@

clean:
	rm -f $(OBJS) $(TARGET)
