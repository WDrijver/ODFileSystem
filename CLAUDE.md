# ODFileSystem (Apollo fork) — project notes

This project is part of **Apollo Projects**: the central project
instructions (knowledge base first, lessons back to it, toolchain
ApolloCrossDev, the test devices, work style) apply here. This file holds
only what is specific to this fork.

Read at the start of every session: `ROADMAP.md` (status, open items,
decisions) and `MEMORY.md` (working facts). Upstream's own docs are
`README.md` and `docs/` (architecture, ROM profile, testing).

## What this project is

ODFileSystem, Stefan Reinauer's read-only optical-disc file system
handler for AmigaOS (ISO 9660, Rock Ridge, Joliet, UDF, HFS/HFS+, CDDA),
with host-side tools and tests. This repository, **WDrijver/ODFileSystem**
(public, a fork of `reinauer/ODFileSystem`), carries the Apollo build:
the ApolloCrossDev Makefile support and the "ACD Support" changes.
Default branch `main`. Submodule: `3rdparty/libcodesets`.

On the V4 it mounts CD images that sagasd.device presents as a CD-ROM
(DosType `CD01`, 2048-byte blocks), which is how ApolloCD32 cards and
bootable ISO cards work. The contract is described in sagasd.device's
AGENTS.md ("CD-ROM emulation"): ODFileSystem takes its block size from
`de_SizeBlock` and ignores `de_LowCyl`.

## Target (exception, see ROADMAP)

Upstream builds for AmigaOS 3 (68020+), AmigaOS 4 (PPC) and the host
(tests, tools). The Apollo work adds the ApolloCrossDev/68080 build;
anything meant for upstream keeps the other targets building.

## Rules

- **Upstream first.** Fixes that are not Apollo-specific go upstream as
  pull requests from a topic branch on upstream `main`, without this
  project's CLAUDE.md, MEMORY.md and ROADMAP.md, and only with Willem's
  OK.
- **Host tests first:** `tests/` and `docs/testing.md`; a change to a
  parser or the cache is tested on the host before a V4 run.
- **Public repository:** no lab addresses, tokens or private tool names.
- **Licence:** BSD-2-Clause (`LICENSE`, Stefan Reinauer); keep the notice.
