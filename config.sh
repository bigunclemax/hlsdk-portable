#!/bin/sh
#
# Cross-configure HLSDK for QNX 6.5 / ARMv7.
#
# Usage:
#   SYSROOT=/path/to/qnx-sysroot \
#   PREF=/path/to/toolchain/bin/arm-fmods-nto-qnx6.5.0eabi- \
#   ./config.sh
#
# PREF must include the target triplet and the trailing dash.
# Extra arguments are passed to "waf configure", for example:
#   ./config.sh --out=build-qnx

set -eu

cd "$(dirname "$0")"

: "${SYSROOT:?set SYSROOT to the QNX 6.5 target sysroot}"
: "${PREF:?set PREF to the QNX ARMv7 toolchain prefix}"

# _NO_CPP_INLINES works around the QNX/libstdc++ header clash; keep it in
# sync with public/qnx_math_compat.h.
CXX="${PREF}g++" \
CC="${PREF}gcc" \
STRIP="${PREF}strip" \
LDFLAGS="-lsocket -Wl,--unresolved-symbols=ignore-in-shared-libs -fno-stack-protector -Wl,-rpath-link=$SYSROOT/lib:$SYSROOT/usr/lib" \
CXXFLAGS="-D_HAS_GENERIC_TEMPLATES=0 -D_NO_CPP_INLINES=1 -fno-sized-deallocation -fno-exceptions" \
./waf configure "$@"
