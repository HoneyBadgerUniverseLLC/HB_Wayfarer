# Networking

Ethernet is not operational. The owner observed 0x0149:c1ab on
pcmcia1; only lo0 is available. The NetBSD 10.2 controller refuses I/O
on channel 1. See driver-research.md for source evidence and the
planned pcmcia0 test.

## LAN qualification (pending)

After the card attaches on pcmcia0:

1. On NetBSD, inspect `dmesg` and `ifconfig -a`. Confirm the actual
   interface and physical link before configuring it.
2. On the trusted LAN, configure DHCP with the release's documented
   dhcpcd service (check `man dhcpcd`). Substitute the actual interface
   name when invoking it as an administrator. Do not start it twice.
3. Inspect the assigned address, `netstat -rn`, and DNS resolution.
   Test outbound HTTPS only if supported; on this 16 MB system it may
   be more practical to download files on the Mac.
4. For LAN SSH, first verify sshd is installed and usable with available
   memory. Configure an ordinary user, host keys and key-only login;
   keep root login disabled and verify the host fingerprint locally.
   On the Mac generate a dedicated key (do not overwrite existing keys):

       ssh-keygen -t ed25519 -f ~/.ssh/hp620lx_key

   Install the public key in that user's ~/.ssh/authorized_keys through
   a trusted local transfer; set directory mode 700 and file mode 600.
   Once sshd is configured and running, use the actual account and address:

       ssh -i ~/.ssh/hp620lx_key user@device-address

5. Record interface, DHCP, DNS, route, SSH and available memory results.
   Do not expose SSH publicly or change router forwarding.

No network acceptance criteria have been met yet. Preserve the original
CF card and working kernel.
