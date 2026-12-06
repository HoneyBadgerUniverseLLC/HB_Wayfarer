#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
root=$PWD
# Use official NetBSD 11 release branch; record the checked-out revision.
mkdir -p toolchain
if [ ! -d toolchain/src/.git ]; then
  git clone --depth 1 --branch netbsd-11 https://github.com/NetBSD/src.git toolchain/src
fi
git -C toolchain/src rev-parse HEAD > toolchain/source-revision.txt
cd toolchain/src
./build.sh -U -m hpcsh -O "$root/toolchain/obj" -T "$root/toolchain/tools" -j 4 tools
