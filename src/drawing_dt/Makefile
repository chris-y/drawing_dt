MAKE := make
CC   := ppc-amigaos-gcc
CP	 := copy
RM   := rm -f

CFLAGS := -O2 -Wall -I. -Iinclude -I/SDK/local/common/include/cairo -D__USE_INLINE__
LINK := -nostartfiles
# -use-dynld

# Additional linker libraries
LIBS :=
# -lcairo -lpixman-1 -lfreetype -lfontconfig -lpng12 -lexpat -lz -lpthread

# Name of the "thing" to build
TARGET  := drawing.datatype
VERSION := 53

OBJS := init.o dispatch.o subs.o

$(TARGET): $(OBJS)
	$(CC) $(LINK) -o $@ $^ $(LIBS)

.PHONY: install clean distclean revision

install: $(TARGET)
	$(CP) $(TARGET) SYS:Classes/DataTypes/

clean:
	$(RM) $(TARGET) $(OBJS)

distclean:
	$(RM) $(OBJS)

revision:
	bumprev $(VERSION) $(TARGET)
