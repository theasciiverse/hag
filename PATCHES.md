# Changes from upstream

This is the Asciiverse packaging of
[A Hag amongst the Glyphs](https://github.com/a3qz/hag) by a3qz,
dontworrybhappy and johnathonnow, a roguelike in C89 and curses (MIT, plus a
pint of beer when you meet them: `LICENSE.txt`). Upstream is the `upstream`
remote; this build is upstream's `master` at `215dd4f` (2026-11-13), which is
later than its `v1.0.0` tag, so our tags read `v1.0.0+20261113-av.N`. The
`asciiverse` branch carries the changes below, one small commit each, so that
updates merge easily.

## The game

Rules, dungeon, monsters and texts are upstream's.

## Code

- **Screen** (`src/ui/gui.c`, `src/core/main.c`): the size came from an ioctl
  on stdin, once. It now comes from curses, and the three windows are laid out
  again when the terminal changes size. The message log wrote past its lines
  on a terminal wider than 120 columns (a heap overflow) and lost the ends of
  wrapped messages; it now wraps inside its border.
- **State folder** (`src/util/statedir.c`, `src/core/demo.c`): `--record` and
  `--play` without a file name used `.demo.hag` wherever you stood. It is now
  `demo.hag` in `$XDG_STATE_HOME/hag` (default `~/.local/state/hag`; on
  Windows without that variable `%LOCALAPPDATA%\hag`), and a demo that cannot
  be opened says so. The game has no saves.
- **Session logging** (`src/util/log.c`): off unless `LOG_LEVEL` is set, then
  to stderr. `LOG_LEVEL=info hag 2>hag.log` mirrors the messages and notes the
  seed; `debug` adds every key, and the floor, place and hit points.
- **Explored ground** (`src/ui/colors.c`): it was bold black, which many
  terminals today draw as black on black. With 16 colors or more it is gray.
- **Windows** (`src/ui/colors.h`, `asciiverse/pdcurses/`): builds with
  PDCurses.

## Packaging

- Upstream's workflow is removed on this branch. Its web version (`make web`)
  is not part of our build.
- `asciiverse/build.sh` (new): Linux links ncurses statically in Alpine and
  reads the system's terminfo; macOS uses the system's ncurses; Windows is
  built in MSYS2 with static PDCurses, console version.
- `vendor/pdcurses` (new): PDCurses (public domain) as Tavern ships it. MSYS2's
  own has 64-bit characters, and the Hag keeps characters with their colors in
  ints: there the colors were lost, and the ARM64 build crashed at the start.
- `.github/workflows/asciiverse-release.yml` (new): av archives for all six
  targets plus SHA256SUMS, on a `*-av.*` tag.
- `.github/workflows/asciiverse-smoke.yml`, `asciiverse/smoke-local.py` (new):
  hub's smoke test on six machines against this repo's own release, for the
  time before the title is in the public catalog.
- `asciiverse/record-preview.sh`, `asciiverse/drive.py` (new): the catalog
  preview.
- `asciiverse/hag.toml`, `asciiverse/hag.md`, `asciiverse/hag.cast` (new): the
  catalog manifest, store page and preview.
- `CLAUDE.md`, `PATCHES.md`, `UPSTREAM.md` (new): notes.
