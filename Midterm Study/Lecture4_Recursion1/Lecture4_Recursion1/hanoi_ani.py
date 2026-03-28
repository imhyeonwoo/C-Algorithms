import math
import os
from typing import List, Tuple

import matplotlib.pyplot as plt
from matplotlib import patches, animation

# Output path
out_path = "/mnt/data/hanoi_recursion_animation.gif"

# Problem setup
N = 4
peg_x = [0.0, 1.0, 2.0]
peg_names = ["A", "B", "C"]

# Disk widths/heights
disk_h = 0.18
base_y = 0.0

# Build recursive move list: (disk, from_peg, to_peg)
moves: List[Tuple[int, int, int]] = []

def hanoi(n: int, src: int, aux: int, dst: int) -> None:
    if n == 1:
        moves.append((1, src, dst))
        return
    hanoi(n - 1, src, dst, aux)
    moves.append((n, src, dst))
    hanoi(n - 1, aux, src, dst)

hanoi(N, 0, 1, 2)

# Initial peg state: larger disk index means larger disk
pegs: List[List[int]] = [list(range(N, 0, -1)), [], []]

# Snapshot states after each move
states = [[peg.copy() for peg in pegs]]
for disk, src, dst in moves:
    d = pegs[src].pop()
    assert d == disk
    pegs[dst].append(d)
    states.append([peg.copy() for peg in pegs])

# Helpers
def disk_width(disk: int) -> float:
    # disk 1 is smallest
    return 0.28 + 0.16 * disk

def disk_center_from_state(state: List[List[int]], disk: int) -> Tuple[float, float]:
    for p_idx, peg in enumerate(state):
        if disk in peg:
            level = peg.index(disk)  # 0 is bottom
            return peg_x[p_idx], base_y + disk_h / 2 + level * disk_h
    raise ValueError(f"Disk {disk} not found")

# Build animation segments
# Each move uses 3 phases: up, horizontal, down
frames_per_phase = 8
hold_frames = 4

segments = []
for i, (disk, src, dst) in enumerate(moves):
    before = states[i]
    after = states[i + 1]
    start_x, start_y = disk_center_from_state(before, disk)
    end_x, end_y = disk_center_from_state(after, disk)
    lift_y = N * disk_h + 0.7
    segments.append(
        {
            "disk": disk,
            "before": before,
            "after": after,
            "start": (start_x, start_y),
            "end": (end_x, end_y),
            "lift_y": lift_y,
            "src": src,
            "dst": dst,
            "move_index": i + 1,
        }
    )

total_frames = len(segments) * (3 * frames_per_phase + hold_frames)

def lerp(a: float, b: float, t: float) -> float:
    return a + (b - a) * t

def frame_to_segment(frame_idx: int):
    per_segment = 3 * frames_per_phase + hold_frames
    seg_idx = min(frame_idx // per_segment, len(segments) - 1)
    local = frame_idx % per_segment
    return segments[seg_idx], local

# Figure
fig, ax = plt.subplots(figsize=(7.2, 4.8))
ax.set_xlim(-0.6, 2.6)
ax.set_ylim(-0.15, N * disk_h + 1.1)
ax.axis("off")

# Base
base = patches.Rectangle((-0.45, -0.05), 2.9, 0.08)
ax.add_patch(base)

# Pegs
peg_patches = []
for x in peg_x:
    peg = patches.Rectangle((x - 0.02, 0.0), 0.04, N * disk_h + 0.15)
    peg_patches.append(peg)
    ax.add_patch(peg)

# Labels
for x, name in zip(peg_x, peg_names):
    ax.text(x, -0.10, name, ha="center", va="top", fontsize=13)

title = ax.text(
    1.0, N * disk_h + 0.9,
    "Tower of Hanoi — Recursion Animation",
    ha="center", va="center", fontsize=14
)
subtitle = ax.text(
    1.0, N * disk_h + 0.72,
    "",
    ha="center", va="center", fontsize=11
)

# Disk patches and text
disk_patches = {}
disk_labels = {}
for d in range(1, N + 1):
    w = disk_width(d)
    rect = patches.FancyBboxPatch(
        (0, 0), w, disk_h * 0.88,
        boxstyle="round,pad=0.02,rounding_size=0.03",
        linewidth=1.2
    )
    ax.add_patch(rect)
    txt = ax.text(0, 0, str(d), ha="center", va="center", fontsize=10)
    disk_patches[d] = rect
    disk_labels[d] = txt

def draw_state(state: List[List[int]], moving_disk: int = None, moving_xy: Tuple[float, float] = None):
    # Draw disks from state, except moving disk if overridden
    for d in range(1, N + 1):
        if moving_disk == d and moving_xy is not None:
            cx, cy = moving_xy
        else:
            cx, cy = disk_center_from_state(state, d)
        w = disk_width(d)
        rect = disk_patches[d]
        rect.set_x(cx - w / 2)
        rect.set_y(cy - (disk_h * 0.88) / 2)
        rect.set_width(w)
        rect.set_height(disk_h * 0.88)
        disk_labels[d].set_position((cx, cy))

def update(frame_idx: int):
    seg, local = frame_to_segment(frame_idx)
    disk = seg["disk"]
    sx, sy = seg["start"]
    ex, ey = seg["end"]
    lift_y = seg["lift_y"]

    if local < frames_per_phase:
        t = local / (frames_per_phase - 1)
        cx, cy = sx, lerp(sy, lift_y, t)
        draw_state(seg["before"], moving_disk=disk, moving_xy=(cx, cy))
    elif local < 2 * frames_per_phase:
        t = (local - frames_per_phase) / (frames_per_phase - 1)
        cx, cy = lerp(sx, ex, t), lift_y
        draw_state(seg["before"], moving_disk=disk, moving_xy=(cx, cy))
    elif local < 3 * frames_per_phase:
        t = (local - 2 * frames_per_phase) / (frames_per_phase - 1)
        cx, cy = ex, lerp(lift_y, ey, t)
        draw_state(seg["before"], moving_disk=disk, moving_xy=(cx, cy))
    else:
        draw_state(seg["after"])

    subtitle.set_text(
        f"Move {seg['move_index']}/{len(moves)}: disk {disk}  {peg_names[seg['src']]} → {peg_names[seg['dst']]}"
    )
    return list(disk_patches.values()) + list(disk_labels.values()) + [title, subtitle]

# Initial draw
draw_state(states[0])

ani = animation.FuncAnimation(
    fig, update, frames=total_frames, interval=90, blit=False
)

# Save GIF with Pillow
ani.save(out_path, writer=animation.PillowWriter(fps=12))
plt.close(fig)

print(f"Saved: {out_path}")
print(f"Total moves: {len(moves)}")