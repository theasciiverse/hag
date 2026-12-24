# For upstream

What could go back to [a3qz/hag](https://github.com/a3qz/hag), smallest first.
Nothing has been sent; David decides.

1. The message log's heap overflow on terminals wider than 120 columns, and
   the lost ends of wrapped messages (`add_action` in `src/ui/gui.c`).
2. The layout from curses instead of an ioctl, and on a resize.
3. Gray for explored ground where bold black is invisible.
4. An error when a demo file cannot be opened; `napms` instead of `usleep`,
   which makes the build need no `__NEED_USLEEP__`.
5. The Windows build with PDCurses.
