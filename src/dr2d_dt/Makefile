MAKE := make
CC   := ppc-amigaos-gcc
CP	 := copy
RM   := rm -f

CFLAGS := -O2 -Wall -Iinclude -I../drawing_dt/include -gstabs
LINK := -nostartfiles
# -use-dynld

# Additional linker libraries
LIBS :=

# Name of the "thing" to build
TARGET  := dr2d.datatype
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

