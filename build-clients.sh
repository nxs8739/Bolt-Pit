#!/usr/bin/env bash
# Bolt Pit • SPDX-License-Identifier: GPL-3.0-only
set -euo pipefail
cd -- "$(dirname -- "$0")"
root=$PWD
export DEVKITPRO="${DEVKITPRO:-/opt/devkitpro}"
export DEVKITPPC="${DEVKITPPC:-$DEVKITPRO/devkitPPC}"
export PATH="$DEVKITPPC/bin:$DEVKITPRO/tools/bin:$PATH"
export LC_ALL=C
unset PYTHONOPTIMIZE
jobs=${JOBS:-4}
[[ $jobs =~ ^[1-9][0-9]*$ ]] || { echo 'JOBS must be a positive integer' >&2; exit 1; }
for tool in make python3 sha256sum; do command -v "$tool" >/dev/null || { echo "Missing $tool" >&2; exit 1; }; done
for file in base_rules base_tools bin/powerpc-eabi-{gcc,objcopy,gcc-ar,nm} powerpc-eabi/lib/{ogc,libogc_common}.ld; do
    [[ -f "$DEVKITPPC/$file" ]] || { echo "Missing $DEVKITPPC/$file. See BUILD.md." >&2; exit 1; }
done
[[ $DEVKITPPC == "$DEVKITPRO/devkitPPC" && $DEVKITPRO != *[[:space:]]* ]] || { echo 'Use a matching DEVKITPRO/devkitPPC installation in a path without spaces.' >&2; exit 1; }
"$DEVKITPPC/bin/powerpc-eabi-gcc" --version | head -n 1
work=$(mktemp -d /tmp/boltpit.XXXXXXXX)
trap 'rm -rf -- "$work"' EXIT
export LIBOGC="$work/libogc2"
cp -R Client/Dependencies/libogc2 "$LIBOGC"
(
    cd "$LIBOGC"
    export BASEDIR="$PWD" LWIPDIR="$PWD/lwip" OGCDIR="$PWD/libogc" LIBCDIR="$PWD/libc"
    export BUILD="$PWD/build" DEPS="$PWD/deps" LIBS="$PWD/lib" INCDIR="$PWD/include"
    mkdir -p build/cube deps/cube lib/cube
    # The upstream rule expects a Git checkout. Use the source archive's
    # commit ID so that this also works from a release ZIP, offline.
    cat >include/ogc/libversion.h <<'HEADER'
#pragma once
#define _V_MAJOR_ 2
#define _V_MINOR_ 1
#define _V_PATCH_ 0
#define _V_STRING "libogc2 8b8113b4fc17"
HEADER
    # Avoid querying a parent Git repo in the temporary Makefile.
    sed -i '/^VERSTRING[[:space:]]*:=/cVERSTRING := 8b8113b4fc17' Makefile
    make -j"$jobs" -C build/cube -f "$PWD/Makefile" PLATFORM=cube \
        "$PWD/lib/cube/libogc.a" "$PWD/lib/cube/libbba.a"
)
for variant in GameCube-Compat Dolphin-Responsive; do
    cp -R "Client/$variant" "$work/$variant"
    (
        cd "$work/$variant"
        rm -rf gc
        make -j"$jobs" T=gc
        python3 dol.py gc/game "$work/$variant-rebuilt.dol"
        python3 "$root/Client/check-build.py" "$variant" "$work/$variant-rebuilt.dol"
    )
done
mkdir -p build
for variant in GameCube-Compat Dolphin-Responsive; do
    cp "$work/$variant-rebuilt.dol" build/
done
sha256sum build/{GameCube-Compat,Dolphin-Responsive}-rebuilt.dol
