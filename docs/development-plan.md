# HP 620LX development plan

## 1. Baseline
Initial physical owner test: NetBSD 10.2 GENERIC hpcsh boots, root filesystem and swap work on a 512 MB SiliconSystems CF card. Postfix disabled. Ethernet card appears as manufacturer 0x0149 product 0xc1ab on pcmcia1, not configured; ifconfig lists only lo0. Verify these IDs against the photo or a full dmesg before modifying a driver. Preserve netbsd.gen and the working card. Earlier 11.x references in this repository are research only, not the installed release. Audit scripts and documentation for this distinction.

## 2. Ethernet investigation
Inspect exact NetBSD 10.2 source and GENERIC configuration, PCMCIA controller socket mapping and I/O capabilities, ne and mbe match tables and CIS strings. Existing research suggests pcmcia1 may be memory-only; verify actual 620LX wiring and slot allocation before assuming a missing driver. Check AX88190 hypothesis against primary source. Establish whether a slot change, configuration change or patch is needed. Never blindly add IDs or assume compatible chipset. Record citations and minimal proposed diff.

## 3. Mac cross-build
Audit scripts before execution. Pin official 10.2 source revision and verify release archives; use upstream build.sh -m hpcsh with separate tool/object/destination directories and unprivileged user. Build stock kernel first, then minimal candidate only if justified. Record commands, source commit, hashes, ELF architecture, sizes, compiler output and configuration diff. Do not overwrite netbsd.gen or write raw disks. Stage distinct named kernel and rollback instructions on Mac only. Owner must approve physical boot.

## 4. Network acceptance
After owner boots candidate or changes slot, capture dmesg and ifconfig. Verify interface attach, link, DHCP, routing, DNS, LAN SSH with keys, memory usage; no public exposure or router changes. Avoid promising SSH on 16 MB until tested.

## 5. Storage and software
The separate 2 GB CF layout has booted on both CE and NetBSD; see [qualification](cf-qualification-20261209.md). Preserve the 512 MB baseline. Confirm automatic mounts and CE-to-NetBSD writes, then capture a configured master with owner approval. Run existing make test; extend portable C Life core and terminal frontend, cross-build for SH3 using verified target ABI. Framebuffer graphics later. Keep dependencies small. Distinguish host tests, cross-builds and physical acceptance. No release without owner approval.

## 6. Windows CE native development
Maintain SH-3 Windows CE 2.0 applications, diagnostics, native toolchain and documented physical acceptance here. A MessageBox application and read-only file attribute diagnostic have already run on the physical device; see the CF qualification record. Keep proprietary SDK binaries and ROMs out of Git. Verify the CE ABI and supported APIs before extending applications.

## 7. Project boundary
Wayfarer owns physical hardware, storage, drivers, networking, Windows CE and NetBSD native applications, and native toolchains. [HB Odyssey](https://github.com/HoneyBadgerUniverseLLC/HB_Odyssey) owns emulation, host packaging, guest compatibility and ROM tooling. Coordinate physical ROM acquisition with Odyssey; do not duplicate its implementation.
