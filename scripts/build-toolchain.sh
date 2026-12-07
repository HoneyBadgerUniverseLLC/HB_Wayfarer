#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
root=$PWD
# Use exact release source archives, not a moving branch or an old checkout.
release=10.2
archives="$root/upstream/netbsd-$release"
work="$root/toolchain/netbsd-$release"
url="https://cdn.netbsd.org/pub/NetBSD/NetBSD-$release/source/sets"
mkdir -p "$archives" "$work"
curl -fLsS --max-time 60 "$url/SHA512" -o "$archives/SHA512.part"
mv "$archives/SHA512.part" "$archives/SHA512"
for f in src.tgz syssrc.tgz sharesrc.tgz gnusrc.tgz; do
  expected=$(awk -v f="($f)" '$1=="SHA512" && $2==f && $3=="=" {print $4}' "$archives/SHA512")
  [ "${#expected}" -eq 128 ] || { echo "Missing/invalid SHA512: $f" >&2; exit 1; }
  if [ ! -f "$archives/$f" ] || [ "$(shasum -a 512 "$archives/$f" | awk '{print $1}')" != "$expected" ]; then
    curl -fLsS --max-time 1200 "$url/$f" -o "$archives/$f.part"
    [ "$(shasum -a 512 "$archives/$f.part" | awk '{print $1}')" = "$expected" ] || {
      echo "Checksum mismatch: $f" >&2; exit 1;
    }
    mv "$archives/$f.part" "$archives/$f"
  fi
done
# Extract into a fresh staging directory; never replace an existing source tree.
if [ ! -e "$work/source" ]; then
  stage=$(mktemp -d "$work/source.XXXXXX")
  trap 'rm -rf "$stage"' EXIT
  for f in src.tgz syssrc.tgz sharesrc.tgz gnusrc.tgz; do
    tar -xzf "$archives/$f" -C "$stage"
  done
  test -f "$stage/usr/src/build.sh"
  cp "$archives/SHA512" "$stage/release-SHA512"
  mv "$stage" "$work/source"
  trap - EXIT
fi
cmp "$archives/SHA512" "$work/source/release-SHA512" || {
  echo "Existing source tree manifest differs; review manually." >&2; exit 1;
}
cd "$work/source/usr/src"
./build.sh -U -m hpcsh -O "$work/obj" -T "$work/tools" -D "$work/dest" -j 4 tools
