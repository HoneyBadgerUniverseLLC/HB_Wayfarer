#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
# Keep 10.2 archives separate from earlier, incompatible 11.x downloads.
dest=upstream/netbsd-10.2/binary/sets
mkdir -p "$dest"
cd "$dest"
url=https://cdn.netbsd.org/pub/NetBSD/NetBSD-10.2/hpcsh/binary/sets
curl -fLsS --max-time 60 "$url/SHA512" -o SHA512.part
mv SHA512.part SHA512
for f in base.tgz etc.tgz kern-GENERIC.tgz comp.tgz man.tgz; do
  expected=$(awk -v f="($f)" '$1=="SHA512" && $2==f && $3=="=" {print $4}' SHA512)
  [ "${#expected}" -eq 128 ] || { echo "Missing/invalid SHA512: $f" >&2; exit 1; }
  if [ -f "$f" ] && [ "$(shasum -a 512 "$f" | awk '{print $1}')" = "$expected" ]; then
    echo "Already verified $f"
    continue
  fi
  curl -fLsS --max-time 600 "$url/$f" -o "$f.part"
  actual=$(shasum -a 512 "$f.part" | awk '{print $1}')
  [ "$actual" = "$expected" ] || { echo "Checksum mismatch: $f" >&2; exit 1; }
  mv "$f.part" "$f"
  echo "Verified $f"
done
