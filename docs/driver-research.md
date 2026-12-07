# Ethernet research

The HP 620LX owner observed the TRENDnet TE-CF100 (FCC ID MQ4CFE100) as
manufacturer 0x0149, product 0xc1ab on pcmcia1. It was not configured;
only lo0 was present. The chipset is not established.

## NetBSD 10.2 source findings

The inspected release archive is `upstream/netbsd-10.2/syssrc.tgz`.
Its SHA512 matches the official NetBSD 10.2 source manifest. Paths below
are relative to its extracted `usr/src/sys`.

- `arch/hpcsh/conf/GENERIC:278-284,295-298`: pcmcia0 supports I/O
  and memory cards; pcmcia1 is memory-only. wdc0 attaches on pcmcia1
  (CF slot), wdc1 on pcmcia0 (PC Card slot). ne and mbe attach on pcmcia0.
- `arch/hpcsh/dev/hd64461/hd64461pcmcia.c:425-439`: only channel 0
  receives an I/O bus space. Setting the bus width on channel 1 does
  not provide I/O space.
- The same file, `hd64461pcmcia_chip_io_alloc` (696-720) and
  `hd64461pcmcia_chip_io_map` (729-749), explicitly returns failure
  for CHANNEL_1. Moving Ethernet driver attachments to pcmcia1 in
  GENERIC alone cannot resolve this.
- `dev/pcmcia/pcmciadevs:68-71,290,537-539,561-563`: 0x0149 is shared
  by multiple vendors; 0xc1ab is also used by several different cards.
  The numeric pair is not unique chipset identification.
- `dev/pcmcia/if_ne_pcmcia.c:204-210,232-234`: the Linksys Combo
  EthernetCard ID has DL10019, AX88190 and generic entries. At
  629-640, a nonnegative enet_maddr triggers an explicit address read;
  -1 skips it. Chip-specific paths at 647-696 probe DL10019/DL10022
  or AX88190/AX88790. An ID match does not prove successful attachment.
- No explicit TRENDnet TE-CF100 entry was found in the inspected
  tables. OpenBSD's ne(4) lists it, but this is not proof of NetBSD support:
  https://man.openbsd.org/ne.4

## Next physical test

1. Preserve the installed 512 MB CF card and netbsd.gen.
2. With the machine powered off, leave storage in the CF slot and use
   a suitable 16-bit CF-to-PC Card adapter for the Ethernet card in the
   external PC Card slot (pcmcia0). Verify fit and compatibility first.
3. Boot and capture full dmesg, CIS identification strings and ifconfig -a.
   Record the actual driver, interface, and link result.
4. Only investigate a driver patch if attachment still fails on pcmcia0.
   Do not add an ID blindly or change the channel 1 I/O restriction.

No Ethernet connection or replacement kernel has been qualified.
