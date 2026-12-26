#!/usr/bin/env bash
# Fetch the C runtime libraries that match Steam's exe: a later libcmt.lib and
# libcpmt.lib than the VC8 SP1 ones `make vc8` installs.
#
# 25 CRT functions of Steam's exe differ from SP1's libcmt.lib and are exact in
# this one; GOG's exe is the other way round (#566). Only a real link of Steam's
# exe needs it: `make match` and the compiler do not.
#
# Source: Microsoft's security update KB2538218 v2 for Visual Studio 2005 SP1
# (May 2011), on download.microsoft.com. The code is the same in KB971090 (2009):
# the two differ only in debug type records, so which of them Steam's 2025 link
# used cannot be told from the exe. Nothing is redistributed by this repo.
#
# Needs: curl, 7z (p7zip), cabextract, sha1sum, sha256sum (all in the nix devshell).
# Result (default <repo>/toolchain, override with LB1_TOOLCHAIN):
#   $PREFIX/dist/VS80sp1-KB2538218-v2-X86-INTL.exe   kept so re-runs do not re-download
#   $PREFIX/steam-crt/                               libcmt.lib libcpmt.lib
set -euo pipefail
[ $# -eq 0 ] || { sed -n '2,/^[^#]/s/^# \{0,1\}//p' "$0"; exit 1; }

HERE=$(cd "$(dirname "$0")" && pwd)
PREFIX=${LB1_TOOLCHAIN:-$(cd "$HERE/.." && pwd)/toolchain}
NAME=VS80sp1-KB2538218-v2-X86-INTL.exe
URL=https://download.microsoft.com/download/6/e/d/6ed5f16d-2584-43b0-98c5-b9ecb66dcf23/$NAME
SHA1=d874f4578250bf9220d131d6996258f089e64415   # of the download as first fetched
CAB=PCW_CAB_VS_10866
ID=X86.3643236F_FC70_11D3_A536_0090278A1BB8

mkdir -p "$PREFIX/dist"
exe="$PREFIX/dist/$NAME"
if [ ! -f "$exe" ]; then
  echo ">> downloading $NAME (262 MB) from microsoft.com"
  curl -fL --retry 3 -C - -o "$exe.part" "$URL"
  # a bad download is deleted: resuming it would fail the same way for ever
  echo "$SHA1  $exe.part" | sha1sum -c - || { rm "$exe.part"; exit 1; }
  mv "$exe.part" "$exe"
fi
echo ">> verifying $NAME"
echo "$SHA1  $exe" | sha1sum -c -

work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
echo ">> unpacking (self-extractor -> msp -> cab)"
7z e -y -o"$work" "$exe" "*.msp" > /dev/null
7z e -y -o"$work" "$work"/*.msp "$CAB" > /dev/null
for lib in libcmt libcpmt; do
  cabextract -q -d "$work" -F "FL_${lib}_lib_____$ID" "$work/$CAB"
  mv "$work/FL_${lib}_lib_____$ID" "$work/$lib.lib"
done

echo ">> verifying the libraries"
( cd "$work" && sha256sum -c - << 'SUMS' )
a14b827a4f06e1aa4529acc3189d02964d499aa2d738c213fa52fae4ba3c5e3d  libcmt.lib
f2d0047bcee2dba0c987dd216013600fe2339fae4e007531e630dc62ad7a8938  libcpmt.lib
SUMS
rm -rf "$PREFIX/steam-crt"
mkdir -p "$PREFIX/steam-crt"
mv "$work/libcmt.lib" "$work/libcpmt.lib" "$PREFIX/steam-crt/"
echo ">> done: $PREFIX/steam-crt"
