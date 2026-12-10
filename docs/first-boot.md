# First boot and CF migration

## Working baseline (owner-reported)

- NetBSD 10.2 GENERIC hpcsh boots on the 512 MB SiliconSystems CF card.
- Approximately 350 MB root and 32 MB swap; keyboard and display work.
- Ethernet is detected but not attached. Preserve the working card and
  netbsd.gen unchanged.

## Separate 2 GB CF card (initial migration plan)

The physical V2 layout subsequently passed boot and shared-storage tests;
see [December 9 qualification](cf-qualification-20261209.md).

1. Back up Windows CE RAM data and settings. Booting NetBSD may reset CE.
2. Remove the working 512 MB card before preparing the spare.
   Identify the spare on the Mac with `diskutil list`; verify capacity
   and device identity. Back up its contents.
3. Confirm CE recognizes a FAT16 boot area on the new card. Use the
   NetBSD 10.2 hpcsh installation instructions to plan FAT16, NetBSD
   FFS root and modest swap. Record actual geometry and partition layout.
   Do not erase or partition any device without separate owner approval.
4. Obtain and verify matching 10.2 bootloader, installer kernel and sets.
   Do not reuse unverified files from the earlier 11.x research.
5. Stage the bootloader and installer kernel on CE-readable media.
   Allow at least 7 MB free program memory in CE, choose HP 620LX in
   hpcboot, then follow the installer. Confirm how sets will be accessed
   before partitioning; preserve the boot area.
6. Verify the installed system with `uname -a`, `mount`, `df -h`,
   `swapctl -l`, and dmesg. Test keyboard, display, and storage.
7. If the new card fails, power down and reinstall the unchanged baseline.

The V2 results supersede the initial migration plan above. No disk-writing
commands are supplied or authorized by this document.

Reference: https://wiki.netbsd.org/tutorials/how_to_install_netbsd_on_hpcsh/
