# MEMORY.md: ODFileSystem (Apollo fork) working facts

Facts that change; rules are in CLAUDE.md, plans in ROADMAP.md. Started
2026-12-12 at the import into Apollo Projects; there was no CLAUDE.md,
AGENTS.md or old local Claude memory for this repository.

## State (2026-12-12)

- The fork has two Apollo commits on top of upstream's 2026-07-31 state:
  "Added ApolloCrossDev support" (2026-09-02, Makefile) and "ACD Support"
  (2026-09-29, Makefile, Amiga compat layer, resident, handler).
- Upstream `reinauer/ODFileSystem` `main` is **213 commits ahead** of the
  fork (latest 2026-12-05), including a 68020 big-endian load change.
- ApolloCD32 relies on: `READ CD` unsupported (sense 05/20) disables CD
  audio cleanly in ODFileSystem; it ignores `de_LowCyl`.
