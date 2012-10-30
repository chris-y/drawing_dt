MAKE := make
CC   := ppc-amigaos-gcc
CP	 := copy
RM   := rm -f

CFLAGS := -O2 -Wall -Iinclude -I../drawing_dt/include
LINK := -nostartfiles
# -use-dynld

# Additional linker libraries
LIBS := -lsvgtiny -lxml2 -lz
# -lpthread

# Name of the "thing" to build
TARGET  := svg.datatype
VERSION := 53

OBJS := init.o class.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LINK) -o $@ $^ $(LIBS)

.PHONY: install clean revision

install: $(TARGET)
	$(CP) $(TARGET) SYS:Classes/DataTypes/

clean:
	$(RM) $(TARGET) $(OBJS)

revision:
	bumprev $(VERSION) $(TARGET)

