# HB LX Utilities

Experimental native NetBSD/hpcsh 10.2 utilities for the HP 620LX.
Honey Badger Universe LLC. Project licensing remains subject to owner
approval and the repository provenance review.

Build on macOS with make; run make test for disposable-home PTY tests.
Make hpcsh uses the previously verified NetBSD 10.2 hpcsh sysroot and
SH-3 cross compiler. Override SYSROOT, SHCC and SHSTRIP as necessary.
The target artifact is build/hb-lx, a static ELF32 little-endian SH3
executable. It still requires the system terminal database.

Transfer using a separate CF medium, copy to your home directory,
chmod +x hb-lx, then ./hb-lx. No root privileges needed.
Individual tools: ./hb-lx sysinfo, files, notes, diagnostics.
The launcher uses arrows and Enter; q exits most screens.
Notes supports append/backspace text up to 4095 bytes; Ctrl-S creates
a unique new file in HOME, Ctrl-Q exits (with discard confirmation).
Existing notes are not edited or overwritten. File browsing is read-only,
limited to 256 entries per directory. Diagnostics are non-invasive.
Target an 80x25 console; smaller terminal behavior remains to be qualified.

Host smoke tests passed for launcher, sysinfo, files, diagnostics and
note creation; original files remained unchanged. Native cross build
passed; execution and memory use on physical hardware remain unverified.
