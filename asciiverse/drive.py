"""Plays the hag's dungeon for the preview (asciiverse/record-preview.sh).

    python3 -I drive.py <tmux socket> <session> <log> [seconds] [pace] [head start]

The map is read from the tmux pane, the hero's place from the session log
(LOG_LEVEL=debug). Fights what is near, drinks and picks up what lies about,
and takes the stairs down. The first [head start] keys are played at full
speed, and the recording starts once the file <log>.go exists.
"""
import re
import subprocess
import sys
import time
from collections import deque

SOCK, SESS, LOG = sys.argv[1:4]
LENGTH = float(sys.argv[4]) if len(sys.argv) > 4 else 45
PACE = float(sys.argv[5]) if len(sys.argv) > 5 else 0.12
HEAD = int(sys.argv[6]) if len(sys.argv) > 6 else 0
KEYS = {(1, 0): "j", (-1, 0): "k", (0, -1): "h", (0, 1): "l",
        (-1, -1): "y", (-1, 1): "u", (1, -1): "b", (1, 1): "n"}
FOES = "rkgsmowiGUH"


def tmux(*args):
    return subprocess.run(["tmux", "-L", SOCK, *args], capture_output=True,
                          text=True).stdout


def place():
    """floor, y, x, hp as logged when the game last waited for a key."""
    with open(LOG, errors="replace") as f:
        lines = [l for l in f if " state " in l]
    m = re.search(r"floor (\d+) y (\d+) x (\d+) hp (\d+)", lines[-1])
    return tuple(map(int, m.groups()))


def runs(cells, start, first):
    """How far the way goes on straight ahead, up to a wall."""
    dy, dx = first[0] - start[0], first[1] - start[1]
    n, at = 0, first
    while cells.get(at, "#") == "." and all(
            cells.get((at[0] + a, at[1] + b), "#") not in FOES + "&/)%<>"
            for a in (-1, 0, 1) for b in (-1, 0, 1)):
        n, at = n + 1, (at[0] + dy, at[1] + dx)
    return n


def path(cells, start, wanted, blocked=()):
    seen, queue = {start: None}, deque([start])
    while queue:
        at = queue.popleft()
        if at != start and wanted(at):
            while seen[at] != start:
                at = seen[at]
            return at
        for (dy, dx) in KEYS:
            n = (at[0] + dy, at[1] + dx)
            if n not in seen and cells.get(n, " ") not in "# " and n not in blocked:
                seen[n] = at
                queue.append(n)


worlds, used, keys = {}, set(), 0
begin = time.time()
while time.time() - begin < LENGTH:
    if HEAD and keys == HEAD:
        open(LOG + ".go", "w").close()
        time.sleep(1.2)
        begin, HEAD = time.time(), 0
    pace = PACE if not HEAD else 0.012
    screen = tmux("capture-pane", "-p", "-t", SESS).split("\n")
    text = "\n".join(screen)
    if "What stat" in text and "tat would" in "\n".join(screen[-7:]):
        waiting = [r for r in screen if "What stat" in r]
        if waiting and screen.index(waiting[-1]) >= len([r for r in screen if r]) - 3:
            time.sleep(pace * 8)
            tmux("send-keys", "-t", SESS, "s")
            keys += 1
            time.sleep(pace * 4)
            continue
    if not text.strip() or "You have died" in text:
        break
    floor, y, x, hp = place()
    screen = tmux("capture-pane", "-p", "-t", SESS).split("\n")
    edge = next((r.index("Current HP") - 1 for r in screen if "Current HP" in r), 50)
    rows = next((i for i, r in enumerate(screen) if i > 5 and r[:1] in "lq┌"), 22)
    cy, cx = rows // 2, edge // 2
    world = worlds.setdefault(floor, {})
    for r in range(rows):
        for c, ch in enumerate(screen[r][:edge]):
            if (r, c) != (cy, cx):
                world[(y + r - cy, x + c - cx)] = ch
            else:
                world.setdefault((y, x), ".")
    here = (y, x)
    def go(target):
        tmux("send-keys", "-t", SESS, KEYS[(target[0] - y, target[1] - x)])
    near = lambda p, d: abs(p[0] - y) <= d and abs(p[1] - x) <= d
    foes = [p for p, ch in world.items() if ch in FOES and near(p, 8)]
    things = [p for p, ch in world.items() if ch in "&/)%" and (floor, p) not in used]
    keys += 1
    if (floor, here) not in used and here in [p for p in things]:
        used.add((floor, here))
    step = path(world, here, lambda p: p in foes)
    if step is None or not foes:
        step = path(world, here, lambda p: p in things and near(p, 20))
        if step in things:
            go(step)
            time.sleep(pace)
            tmux("send-keys", "-t", SESS, "q" if world[step] == "&" else "e")
            used.add((floor, step))
            world[step] = "."
            time.sleep(pace * 4)
            continue
    if step is None:
        step = path(world, here, lambda p: world[p] == ">")
        if step and world[step] == ">":
            go(step)
            time.sleep(pace)
            tmux("send-keys", "-t", SESS, ">")
            time.sleep(pace * 8)
            continue
    if step is None:
        step = path(world, here, lambda p: any((p[0] + dy, p[1] + dx) not in world for dy, dx in KEYS))
    if step is None:
        break
    walls = sum(world.get((y + dy, x + dx), "#") in "# " for dy, dx in KEYS)
    if not foes and walls >= 5 and runs(world, here, step) >= 4:
        tmux("send-keys", "-t", SESS, KEYS[(step[0] - y, step[1] - x)].upper())
        time.sleep(max(pace, 0.03) * 2)
        continue
    go(step)
    time.sleep(pace * (2 if world[step] in FOES else 1))
if "You have died" in tmux("capture-pane", "-p", "-t", SESS):
    time.sleep(2.5)
    tmux("send-keys", "-t", SESS, "Space")
print("keys", keys, "at", place(), file=sys.stderr)
