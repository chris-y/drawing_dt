MAKE := make

.PHONY: all install clean

all:
	$(MAKE) -C drawing_dt all
	$(MAKE) -C dr2d_dt all
	$(MAKE) -C svg_dt all

install:
	$(MAKE) -C drawing_dt install
	$(MAKE) -C dr2d_dt install
	$(MAKE) -C svg_dt install

clean:
	$(MAKE) -C drawing_dt clean
	$(MAKE) -C dr2d_dt clean
	$(MAKE) -C svg_dt clean

