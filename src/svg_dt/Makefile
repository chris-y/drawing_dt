MAKE := make
CC   := gcc
CP	 := copy
RM   := rm -f
MAKEDT = RX REXX:MakeDT.rexx
STRIP := strip -R.comment
DEBUG := -gstabs

CFLAGS := -O2 -Wall -Iinclude -I../drawing_dt/include $(DEBUG)
LINK := -nostartfiles

# Additional linker libraries
LIBS := -lsvgtiny -ldom -lwapcaplet -lparserutils -lexpat

# Name of the "thing" to build
TARGET  := svg.datatype
DT_DESC = SVG
VERSION := 53

OBJS := init.o class.o

all: $(TARGET) $(DT_DESC)

$(TARGET): $(OBJS)
	$(CC) $(LINK) -o $@ $^ $(LIBS)

$(DT_DESC): $(DT_DESC).dt svg_desc
	$(STRIP) svg_desc
	$(MAKEDT) $(DT_DESC).dt $(DT_DESC)

svg_desc: svg_desc.o
	$(CC) $(LINK) -nostartfiles -o svg_desc svg_desc.o

.PHONY: install clean revision

install: $(TARGET) $(DT_DESC)
	$(CP) $(TARGET) SYS:Classes/DataTypes/
	$(CP) $(DT_DESC) DEVS:DataTypes/

clean:
	$(RM) $(TARGET) $(OBJS)

revision:
	bumprev $(VERSION) $(TARGET)

