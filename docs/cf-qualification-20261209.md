# Jornada 620LX: 2 GB CF qualification

2026-12-09. Physical HP Jornada 620LX, Windows CE 2.0 and NetBSD 10.2
(hpcsh GENERIC). InnoDisk iCF4000 2GB, 4,094,496 sectors of 512 bytes.

The card was first formatted in CE. Mac inspection confirmed FAT16, start
sector 63 and 32 KiB clusters. A new image matched those observed parameters;
the exact native boot sector was not captured.

## Corrected layout (V2)

| Device | Start sector | Sectors | Use |
| --- | ---: | ---: | --- |
| wd0a | 2047248 | 740032 | FFS root |
| wd0b | 2787280 | 65535 | Swap |
| wd0c | 0 | 4094496 | Raw disk, reserved |
| wd0d | 63 | 2047185 | FAT16 shared with CE |
| wd0e | 2852816 | 1241680 | FFS work |

The first version incorrectly assigned swap to wd0c. The SH3 disklabel
header defines RAW_PART as 2; the disk driver bypasses partition offset
for raw access. Swap use coincided with loss of the FAT boot signature.
V2 reserves c, assigns b to swap, and relocates the work partition to e.
The original image was preserved. This is a strong explanation for the
observed corruption, not a proof of every earlier CF failure.

## Hardware results

- CE recognized the FAT16 partition and launched HPCBOOT Build 14.
- NetBSD booted to login with swap active on wd0b.
- Mounted /work (601 MiB filesystem, 571 MiB available) and /dos
  (999 MiB filesystem, 994 MiB available).
- Root: 350 MiB filesystem, 146 MiB available.
- Wrote ODYSSEY.TXT in NetBSD, read it back, halted and opened it
  in Pocket Word on CE: "Honey Badger was here".
- Added and inspected these entries in /etc/fstab:

      /dev/wd0e /work ffs rw 1 2
      /dev/wd0d /dos msdos rw 0 0

Automatic mounting after a further boot, CE-to-NetBSD write testing and
a read-back golden master capture remain pending. The V2 image is
boot-tested but predates the on-device mount configuration. No ROMs,
disk images or proprietary binaries are distributed.

Native CE SH3 development also produced a working MessageBox application
and read-only file attribute diagnostic on physical hardware. The original
DDI.DLL reports ROM attributes (0x00002047). HP's archived DDI patch has
been located, but installation has not succeeded. No ROM extraction,
emulator guest boot or firmware modification is claimed.
