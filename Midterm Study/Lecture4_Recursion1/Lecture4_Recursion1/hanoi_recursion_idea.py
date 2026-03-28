import matplotlib
matplotlib.rcParams["font.family"] = "DejaVu Sans"

import matplotlib.pyplot as plt
from matplotlib import patches, animation

out_path = "/mnt/data/hanoi_recursion_idea_english.gif"

frames_data = [
    {
        "title": "Tower of Hanoi — Recursive Idea",
        "left_stack": [4, 3, 2, 1],
        "mid_stack": [],
        "right_stack": [],
        "highlight": "Whole problem: H(4, A -> C)",
        "explain": "To move disk 4, first move the top n-1 disks out of the way."
    },
    {
        "title": "1) First solve H(3, A -> B)",
        "left_stack": [4],
        "mid_stack": ["3-disk block"],
        "right_stack": [],
        "highlight": "Think of H(3) as already solved",
        "explain": "Conceptually treat the top 3 disks as one recursive subproblem."
    },
    {
        "title": "2) Move the largest disk",
        "left_stack": [],
        "mid_stack": ["3-disk block"],
        "right_stack": [4],
        "highlight": "Move disk 4: A -> C",
        "explain": "Now the largest disk can move because the top stack is cleared."
    },
    {
        "title": "3) Solve H(3, B -> C)",
        "left_stack": [],
        "mid_stack": [],
        "right_stack": [4, "3-disk block"],
        "highlight": "Move the n-1 disks back",
        "explain": "The same recursive idea is applied again."
    },
    {
        "title": "Final recursive formula",
        "left_stack": [],
        "mid_stack": [],
        "right_stack": [4, 3, 2, 1],
        "highlight": "H(n) = H(n-1) + 1 + H(n-1)",
        "explain": "This pattern repeats until the base case H(1)."
    },
]

peg_x = [0, 1, 2]
disk_h = 0.18

def disk_width(item):
    if isinstance(item, str):
        return 1.0
    return 0.25 + 0.15 * item

fig, ax = plt.subplots(figsize=(8, 5))
ax.set_xlim(-0.6, 2.6)
ax.set_ylim(-0.2, 1.9)
ax.axis("off")

base = patches.Rectangle((-0.45, -0.03), 2.9, 0.06, fill=False)
ax.add_patch(base)

for x in peg_x:
    ax.add_patch(patches.Rectangle((x - 0.02, 0), 0.04, 1.05, fill=False))

for x, name in zip(peg_x, ["A", "B", "C"]):
    ax.text(x, -0.08, name, ha="center", va="top", fontsize=12)

title_text = ax.text(1, 1.72, "", ha="center", va="center", fontsize=16)
highlight_text = ax.text(1, 1.47, "", ha="center", va="center", fontsize=13)
explain_text = ax.text(1, 1.24, "", ha="center", va="center", fontsize=11)

disk_patches = []
disk_labels = []

def clear_disks():
    global disk_patches, disk_labels
    for p in disk_patches:
        p.remove()
    for t in disk_labels:
        t.remove()
    disk_patches = []
    disk_labels = []

def draw_stack(stack, peg_idx):
    x = peg_x[peg_idx]
    for level, item in enumerate(stack):
        y = disk_h / 2 + level * disk_h
        w = disk_width(item)
        rect = patches.FancyBboxPatch(
            (x - w / 2, y - 0.07),
            w, 0.14,
            boxstyle="round,pad=0.02,rounding_size=0.03",
            linewidth=1.2
        )
        ax.add_patch(rect)
        disk_patches.append(rect)
        txt = ax.text(x, y, str(item), ha="center", va="center", fontsize=10)
        disk_labels.append(txt)

def update(i):
    frame = frames_data[i]
    clear_disks()
    draw_stack(frame["left_stack"], 0)
    draw_stack(frame["mid_stack"], 1)
    draw_stack(frame["right_stack"], 2)
    title_text.set_text(frame["title"])
    highlight_text.set_text(frame["highlight"])
    explain_text.set_text(frame["explain"])
    return disk_patches + disk_labels + [title_text, highlight_text, explain_text]

ani = animation.FuncAnimation(fig, update, frames=len(frames_data), interval=1400)
ani.save(out_path, writer=animation.PillowWriter(fps=1))
plt.close(fig)

print(f"Saved English GIF: {out_path}")