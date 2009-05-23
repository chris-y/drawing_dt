MAKE   = make
CC     = gcc
CP	   = copy
RM     = delete

# Change these as required
#OPTIMIZE = -O3 -maxoptpasses=15
DEBUG = 
CFLAGS = $(OPTIMIZE) $(DEBUG) -I. -Iinclude -D__USE_INLINE__ -mcrt=clib2

# Flags passed to gcc during linking
LINK = $(OPTIMIZE) $(DEBUG)

# Additional linker libraries
LIBS =

# Name of the "thing" to build
TARGET  = drawing.datatype
VERSION = 53

# Source code files used in this project
# Add any additional files to this line

SRCS = init.c dispatch.c subs.c

# -------------------------------------------------------------
# Nothing should need changing below this line

OBJS = $(SRCS:.c=.o)
# Rules for building

$(TARGET): $(OBJS)
	$(CC) $(LINK) -final -nostdlib -o $(TARGET) $(OBJS) $(LIBS)

.PHONY: install
install: $(TARGET)
	$(CP) $(TARGET) SYS:Classes/DataTypes/

.PHONY: clean
clean:
	$(RM) $(TARGET) $(OBJS)

.PHONY: distclean
distclean:
	$(RM) $(OBJS)

.PHONY: revision
revision:
	bumprev $(VERSION) $(TARGET)
