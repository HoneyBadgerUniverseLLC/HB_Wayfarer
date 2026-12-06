# Ethernet research
NetBSD 11 branch GENERIC hpcsh includes ne* at pcmcia0. pcmcia0 supports I/O and memory cards; pcmcia1 is memory only. Driver source includes AX88190/AX88790 handling. No explicit TRENDnet TE-CF100 or CFE100 name found in inspected NetBSD tables. OpenBSD ne(4) explicitly lists TE-CF100; see https://man.openbsd.org/ne.4. Do not assume chipset or patch until hardware CIS and dmesg are available.
Use CF-to-PCMCIA adapter in I/O-capable slot if required, leaving CF storage slot available. Confirm both devices can coexist.
