# OpenBTS-UMTS 2027

A maintenance fork of OpenBTS-UMTS that fixes several latent packet-core
bugs, adds Band VII (2600 MHz) radio support, and hardens the uplink
receiver. Developed and run only on an isolated, RF-shielded lab bench.

## Changes in this fork

- **SGSN:** fix a dangling routing-area-identity temporary in `raLoad()` that
  corrupted the RAI sent to the mobile.
- **SGSN/UMTS:** clear stale radio-bearer state when a connection goes idle, so
  a later attach on the same cell is not refused a dedicated channel (lets a UE
  reconnect without restarting the cell).
- **UMTS:** guard dedicated-channel allocations below the turbo encoder's
  minimum transport-block size (previously an assertion and process exit).
- **UMTS:** Band VII (2600 MHz) downlink/uplink support and configuration.
- **UMTS:** correct uplink receive framing/alignment and add per-slot channel
  estimation on the dedicated data channel.
- **apps:** bind the CLI console socket at the expected path.
- **build:** disable `_FORTIFY_SOURCE` for toolchains that abort under it.

## Building

Install the build dependencies with the bundled script (it lists the packages,
including UHD and the autotools):

    ./install_dependences.sh

The RRC ASN.1 sources under `ASN/` are generated from `rrc.asn1` by `asn1c`, so
an `asn1c` build must be on `PATH`. Then:

    git submodule update --init          # NodeManager
    ./autogen.sh                         # if autoreconf stops, first run:
                                         #   libtoolize --copy --force
    ./configure
    make -j"$(nproc)"

The binary is `apps/OpenBTS-UMTS`; the generated ASN.1 C files are not tracked.
Verified to build with `make -j` from a clean clone on Ubuntu 24.04 and 26.04.

## Lineage and license

Forked from OpenBTS-UMTS (the "reloaded" line by PentHertz / EurecatSecurity;
originally Range Networks). Licensed under the GNU AGPL-3.0 — see `COPYING`;
original authorship is retained in `AUTHORS`.

## Companion project

This cell is general-purpose OpenBTS-UMTS and needs no particular handset. It is
also the base station used by the NoModem ESP32-S31 software-UMTS work: that
project runs a software-defined WCDMA UE against this cell on an isolated bench.
The pairing lives in the NoModem repository; nothing here depends on it.

## Supported radios

USRP (B200/B210/B205-mini, X300/X310, N200/N210, USRP2) and LimeSDR
(experimental), through UHD.
