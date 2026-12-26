#!/bin/sh
set -eu
cd "$(dirname "$0")/../.."
out=$(mktemp)
trap 'rm -f "$out"' EXIT
"${CXX:-g++}" -std=gnu++11 -O2 -ffunction-sections -fdata-sections -Wl,--gc-sections \
    -I. -IUMTS -ICommonLibs -IGSM -IGlobals -IControl -ITRXManager -ISIP -ISGSNGGSN \
    UMTS/test/BandTest.cpp UMTS/UMTSCommon.cpp apps/GetConfigurationKeys.cpp -o "$out"
"$out"
