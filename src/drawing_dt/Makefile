MAKE   = make
CC     = gcc
CP	   = copy
RM     = delete

# Change these as required
#OPTIMIZE = -O3 -maxoptpasses=15
DEBUG = #-DDEBUG
CFLAGS = $(OPTIMIZE) $(DEBUG) -I. -Iinclude -I SDK:local/common/include/cairo -D__USE_INLINE__

# Flags passed to gcc during linking
LINK = $(OPTIMIZE) $(DEBUG) -nostartfiles
# -use-dynld

# Additional linker libraries
LIBS =
# -lcairo -lpixman-1 -lfreetype -lfontconfig -lpng12 -lexpat -lz -lpthread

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
	$(CC) $(LINK) -o $(TARGET) $(OBJS) $(LIBS)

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
