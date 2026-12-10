CC = cc
CFLAGS = -Os -Wall -Wextra -std=c99
SHCC = $(HOME)/netbsd-dev/tools/bin/shle--netbsdelf-gcc
SHSTRIP = $(HOME)/netbsd-dev/tools/bin/shle--netbsdelf-strip
SYSROOT = $(HOME)/netbsd-dev/hpcsh-10.2-sysroot
.PHONY: all hpcsh clean test
all: build/hb-lx-host
build/hb-lx-host: hbapps.c
	mkdir -p build
	$(CC) $(CFLAGS) -o $@ $< -lcurses
hpcsh: build/hb-lx
build/hb-lx: hbapps.c
	mkdir -p build
	$(SHCC) --sysroot="$(SYSROOT)" -B"$(SYSROOT)/usr/lib/" -L"$(SYSROOT)/usr/lib" -m3 $(CFLAGS) -static -o $@ $< -lcurses -lterminfo
	$(SHSTRIP) $@
test: all
	python3 smoke.py
clean:
	rm -rf build
