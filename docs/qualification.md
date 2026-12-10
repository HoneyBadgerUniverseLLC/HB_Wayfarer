# Qualification

## Owner-reported physical results

- NetBSD 10.2 boots on the 512 MB SiliconSystems CF card.
- Root approximately 350 MB, swap 32 MB; keyboard and display work.
- Ethernet detected on pcmcia1 but not configured; lo0 only.

See [December 9 CF qualification](cf-qualification-20261209.md) for
physical 2 GB boot and shared-storage results.

## Pending

- [ ] Capture full dmesg and preserve the working baseline and CE backup.
- [ ] Verify matching official 10.2 bootloader, installer and binary sets.
- [ ] Test Ethernet through the I/O-capable pcmcia0 slot.
- [ ] Identify chipset and investigate driver only if needed.
- [x] Qualify a separate 2 GB CF with FAT16, FFS root, work and safe swap.
- [ ] Verify automatic mounts and capture the configured master.
- [ ] Qualify DHCP, DNS, routing, outbound connectivity and LAN-only SSH.
- [ ] Cross-build and test native TesseraGrid on SuperH.

Host tests do not establish physical SuperH acceptance. No release without
owner approval.
