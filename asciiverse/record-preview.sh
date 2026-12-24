#!/bin/sh
# Records the 100x30 catalog preview, asciiverse/hag.cast (hub/RECORDING.md):
# asciiverse/drive.py goes down the dungeon. asciinema records a tmux pane
# (own socket, no status line, no user config) that drive.py reads and plays
# into; the first keys are played before the recording starts. Needs
# asciinema 3 and tmux.
#   asciiverse/record-preview.sh out/hag [out.cast] [seed] [head start] [seconds]
set -eu
binary=$(cd "$(dirname "$1")" && pwd)/$(basename "$1")
here=$(cd "$(dirname "$0")" && pwd)
out=${2:-$here/hag.cast}
seed=${3:-3}
head=${4:-0}
seconds=${5:-50}
home=$(mktemp -d)
sock=avrec$$
trap 'tmux -L $sock kill-server 2>/dev/null; rm -rf "$home"' EXIT
mkdir "$home/bin" && cp "$binary" "$home/bin/hag"
cd "$home"  # nothing in the recording names a local path
export HOME="$home" XDG_STATE_HOME="$home/state" PATH="$home/bin:$PATH" \
  USER=player LOGNAME=player TERM=xterm-256color COLORTERM=truecolor LANG=C.UTF-8
LOG_LEVEL=debug tmux -L "$sock" -f /dev/null new-session -d -s rec -x 100 -y 30 \
  "hag -s $seed 2>log" \; set -g status off
sleep 0.5
tmux -L "$sock" send-keys -t rec .
sleep 0.2
python3 -I "$here/drive.py" "$sock" rec "$home/log" "$seconds" 0.13 "$head" &
drive=$!
while [ "$head" -gt 0 ] && [ ! -e log.go ] && kill -0 $drive; do sleep 0.1; done
asciinema rec --headless --overwrite -q --window-size 100x30 --idle-time-limit 2 \
  --capture-env "TERM,COLORTERM,LANG" --title "A Hag amongst the Glyphs" \
  --command "tmux -L $sock attach -t rec" "$out" &
rec=$!
wait "$drive"
sleep 1
tmux -L "$sock" kill-server 2>/dev/null || true
wait "$rec" || true
