"""Host-only smoke tests with disposable HOME and terminal."""
import os
import pty
import select
import subprocess
import tempfile
import time
import fcntl
import termios
import struct
from pathlib import Path

binary = Path(__file__).resolve().parent / "build/hb-lx-host"

def session(mode, keys, expected, home):
    master, slave = pty.openpty()
    fcntl.ioctl(slave, termios.TIOCSWINSZ, struct.pack("HHHH", 25, 80, 0, 0))
    p = subprocess.Popen([str(binary), mode], cwd=home, stdin=slave,
                         stdout=slave, stderr=slave,
                         env={**os.environ, "TERM": "vt100", "HOME": home})
    os.close(slave)
    output = bytearray()
    try:
        for key in [b""] + keys:
            if key:
                os.write(master, key)
            end = time.monotonic() + 0.25
            while time.monotonic() < end:
                if select.select([master], [], [], 0.05)[0]:
                    try:
                        output.extend(os.read(master, 65536))
                    except OSError:
                        break
        p.wait(timeout=5)
        assert p.returncode == 0 and expected in output, (mode, output[-500:])
    finally:
        if p.poll() is None:
            p.kill()
            p.wait()
        os.close(master)
    print("PASS:", mode)

with tempfile.TemporaryDirectory() as home:
    Path(home, "test-directory").mkdir()
    Path(home, "original.txt").write_text("unchanged")
    session("launcher", [b"\r", b"q", b"q"], b"HB SysInfo", home)
    session("sysinfo", [b"r", b"q"], b"HB SysInfo", home)
    session("files", [b"r", b"q"], b"test-directory", home)
    session("diagnostics", [b"x", b"q"], b"Key code: 120", home)
    session("notes", [b"hello", b"\x13", b"\x11"], b"Saved:", home)
    notes = list(Path(home).glob("hb-note-*"))
    assert len(notes) == 1 and notes[0].read_text() == "hello"
    session("notes", [b"second", b"\x13", b"\x11"], b"Saved:", home)
    assert sorted(p.read_text() for p in Path(home).glob("hb-note-*")) == ["hello", "second"]
    assert Path(home, "original.txt").read_text() == "unchanged"
    print("PASS: separate note files, original unchanged")
