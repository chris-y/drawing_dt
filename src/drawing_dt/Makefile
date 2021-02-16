MAKE := make
CC   := gcc
CP	 := copy
RM   := rm -f

CFLAGS := -O2 -Wall -Iinclude -D__USE_INLINE__
# -gstabs
LINK := -nostartfiles

# Additional linker libraries
LIBS :=

# Name of the "thing" to build
TARGET  := drawing.datatype
VERSION := 53

OBJS := init.o dispatch.o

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
