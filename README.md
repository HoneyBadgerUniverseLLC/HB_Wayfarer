# HB NetBSD/SuperH

Honey Badger Universe LLC

Native NetBSD/hpcsh on the HP 620LX. Hardware qualification, networking,
and a lightweight TesseraGrid port. Because it's there.

## Current status

- NetBSD 10.2 boots on the original HP 620LX (SH-3, 16 MB RAM), using a
  512 MB CF card. Keyboard and display work.
- Ethernet is detected but not configured. Release source inspection
  confirms that pcmcia1 lacks I/O support; testing pcmcia0 is next.
- A separate 2 GB CF card is planned for migration testing.
- Release-pinned download and cross-toolchain scripts are available;
  the complete cross-build has not yet been qualified.
- The portable Conway Life core passes host tests, including exhaustive
  small-grid cases. Native SuperH execution remains untested.

## Development

Run `make test` on the host. See [hardware](docs/hardware.md),
[first boot](docs/first-boot.md), [Ethernet research](docs/driver-research.md),
[networking](docs/networking.md), and [qualification](docs/qualification.md).
Start with [AI-KICKOFF.md](AI-KICKOFF.md) for development tasks.

Preserve the working CF card. This is development work, not a replacement
NetBSD distribution or a qualified installation image.
