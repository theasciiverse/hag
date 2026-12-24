#!/bin/sh
# Builds the Hag for the Asciiverse catalog into out/hag (hag.exe).
#   Linux:   docker run --rm -v "$PWD":/src -w /src alpine:3.22 sh asciiverse/build.sh
#            (static against Alpine's ncurses; reads the system's terminfo)
#   macOS:   sh asciiverse/build.sh           (the system's ncurses)
#   Windows: sh asciiverse/build.sh   in an MSYS2 UCRT64 or CLANGARM64 shell
#            (with the PDCurses in vendor/)
set -eu
if [ -f /etc/alpine-release ]; then
  apk add --no-cache build-base ncurses-dev ncurses-static >/dev/null
fi
flags="-std=c89 -O2 -Wall -Wextra $(ls -d src/*/ | sed 's/^/-I/' | tr '\n' ' ')"
case "$(uname -s)" in
  MINGW*|MSYS*|UCRT*|CLANG*)
    # PDCurses defines bool, true and false from C99 on. It is built here, from
    # vendor/, because MSYS2's has 64-bit characters and the Hag keeps its
    # characters, colors included, in ints
    pdc="-Iasciiverse/pdcurses -Ivendor/pdcurses -DPDC_WIDE -DPDC_FORCE_UTF8"
    mkdir -p out/pdcurses
    (cd out/pdcurses && ${CC:-cc} -c -O2 -w -I../../vendor/pdcurses \
      -DPDC_WIDE -DPDC_FORCE_UTF8 \
      ../../vendor/pdcurses/pdcurses/*.c ../../vendor/pdcurses/wincon/*.c)
    make clean >/dev/null
    make CC="${CC:-cc}" CC_FLAGS="$flags -std=gnu99 $pdc" \
      LINKS="out/pdcurses/*.o -static -lwinmm"
    exe=.exe ;;
  Darwin)
    make clean >/dev/null
    make CC=clang CC_FLAGS="$flags"
    exe= ;;
  *)
    make clean >/dev/null
    links="-static -lpanelw -lncursesw"
    [ -f /etc/alpine-release ] || links="-lpanel -lncurses"
    make CC=cc CC_FLAGS="$flags" LINKS="$links"
    exe= ;;
esac
strip "out/hag$exe"
