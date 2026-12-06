# First boot
1. Back up Windows CE RAM data/settings and existing 4 GB CF contents before booting NetBSD. Booting NetBSD can reset CE data.
2. Identify CF reader disk with diskutil list; no erase until owner confirms exact device.
3. Follow release INSTALL documentation in upstream. Stage verified hpcboot-sh3.exe and installation netbsd.gz on CE-readable media. Confirm partition/install-set access before partitioning.
4. In CE adjust memory allocation to permit at least 7 MB free program memory. Choose HP 620LX in hpcboot and select installer kernel.
5. Capture installer screen and dmesg; install minimal base and generic kernel with etc set. Add other sets when appropriate. Preserve bootable FAT partition per documented procedure.
6. Test Ethernet in I/O-capable slot, DHCP, DNS and LAN SSH before outbound connectivity. Avoid public inbound exposure.
Reference: https://wiki.netbsd.org/tutorials/how_to_install_netbsd_on_hpcsh/
