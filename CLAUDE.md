# A Hag amongst the Glyphs (Asciiverse packaging)

A roguelike by a3qz, dontworrybhappy and johnathonnow (C89, curses and panel,
MIT plus a pint), packaged for the Asciiverse catalog (id `hag`, kind `game`,
genre `roguelike`). Not our code: keep our changes small and separate, and
list every one in PATCHES.md.

- `upstream` is github.com/a3qz/hag (branch `master`); ours is branch
  `asciiverse`, `origin` github.com/theasciiverse/hag. Never push upstream's
  tags. `LICENSE.txt` ships whole.
- Build: `make` (upstream's, with -Werror), or `asciiverse/build.sh` as the
  release does. C89: declarations first, no `//` comments.
- Release: tag `v<upstream version>+<date of its commit>-av.<n>`.
- No saves; demos in `$XDG_STATE_HOME/hag`. Scripted runs set a scratch `HOME`
  and `XDG_STATE_HOME` in the same command.
- Preview: `asciiverse/record-preview.sh out/hag`.
- Catalog drafts: `asciiverse/hag.toml` and `.md`, copied to hub.
