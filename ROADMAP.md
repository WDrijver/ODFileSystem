# ROADMAP.md: ODFileSystem (Apollo fork)

The progress tracker for the Apollo work on ODFileSystem. Keep it
current.

## Status

- Apollo build on upstream's 2026-07-31 state; upstream is 213 commits
  ahead. Joined Apollo Projects on 2026-12-12.

## Open items

- [ ] Rebase the two Apollo commits onto upstream `main` (or merge
      upstream), and rebuild with ApolloCrossDev; test a CD image card and
      a bootable ISO card on a V4.
- [ ] Decide which parts of "ACD Support" should go upstream (build
      support for ApolloCrossDev) and offer them to Stefan Reinauer, with
      Willem's OK.
- [ ] **Target exception (Willem):** proposed text for the hub
      instructions: "Exception, ODFileSystem: an upstream multi-platform
      handler (AmigaOS 3 68020+, AmigaOS 4 PPC, host tests). The fork adds
      the ApolloCrossDev/68080 build and keeps upstream's targets."

## Decisions

- 2026-12-12: joined Apollo Projects; one main repo, no satellites.
