#!/bin/sh
set -eu
cd "$(dirname "$0")/../upstream/sets"
url=https://cdn.netbsd.org/pub/NetBSD/NetBSD-11.1/hpcsh/binary/sets
curl -fLsS --max-time 60 "$url/SHA512" -o SHA512
for f in base.tgz etc.tgz kern-GENERIC.tgz comp.tgz man.tgz; do
  curl -fLsS --max-time 180 "$url/$f" -o "$f.part"
  expected=$(awk -v f="($f)" '$2==f {print $4}' SHA512)
  actual=$(shasum -a 512 "$f.part" | awk '{print $1}')
  test -n "$expected" && test "$actual" = "$expected"
  mv "$f.part" "$f"
  echo "Verified $f"
done
