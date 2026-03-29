import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation
from matplotlib.colors import ListedColormap, BoundaryNorm

# Original canvas
original = np.array([
    [0,0,0,0,0,0,0],
    [0,0,1,1,1,0,0],
    [0,1,0,0,0,1,0],
    [0,1,0,0,0,1,0],
    [0,1,0,0,1,0,0],
    [0,0,1,1,1,0,0],
    [0,0,0,0,0,0,0]
], dtype=int)

canvas = original.copy()
H, W = canvas.shape

# State codes for display
# 0 empty, 1 wall, 3 filled, 4 current cell highlight
display_frames = []
messages = []

def capture_frame(x, y, message):
    disp = canvas.copy()
    if 0 <= x < W and 0 <= y < H:
        # highlight current cell on top of current state
        disp[y, x] = 4
    display_frames.append(disp)
    messages.append(message)

def recur_fill(x, y, depth=0):
    indent = "  " * depth

    # Step 1: entering the function
    if not (0 <= x < W and 0 <= y < H):
        capture_frame(-1, -1, f"{indent}recur_fill({x}, {y}) -> stop: out of bounds")
        return

    capture_frame(x, y, f"{indent}recur_fill({x}, {y}) -> inspect cell")

    # Step 2: boundary/filled checks
    if canvas[y, x] == 1:
        capture_frame(x, y, f"{indent}cell ({x}, {y}) is a WALL (1) -> stop")
        return

    if canvas[y, x] != 0:
        capture_frame(x, y, f"{indent}cell ({x}, {y}) is already FILLED ({canvas[y, x]}) -> stop")
        return

    # Step 3: fill current cell
    canvas[y, x] = 3
    capture_frame(x, y, f"{indent}cell ({x}, {y}) was EMPTY (0) -> fill with 3")

    # Step 4: recursive calls in order
    capture_frame(x, y, f"{indent}go LEFT  to ({x-1}, {y})")
    recur_fill(x - 1, y, depth + 1)

    capture_frame(x, y, f"{indent}go RIGHT to ({x+1}, {y})")
    recur_fill(x + 1, y, depth + 1)

    capture_frame(x, y, f"{indent}go UP    to ({x}, {y-1})")
    recur_fill(x, y - 1, depth + 1)

    capture_frame(x, y, f"{indent}go DOWN  to ({x}, {y+1})")
    recur_fill(x, y + 1, depth + 1)

    capture_frame(x, y, f"{indent}done with ({x}, {y}) -> return")

# Add initial frame
capture_frame(3, 3, "Start: seed = (3, 3)")
recur_fill(3, 3)

# Build animation
cmap = ListedColormap([
    "#ffffff",  # 0 empty
    "#111111",  # 1 wall
    "#ffffff",  # 2 unused
    "#f4c20d",  # 3 filled
    "#ff5a5f",  # 4 current highlight
])
norm = BoundaryNorm([-0.5,0.5,1.5,2.5,3.5,4.5], cmap.N)

fig, ax = plt.subplots(figsize=(7.2, 8.0))
im = ax.imshow(display_frames[0], cmap=cmap, norm=norm)

# draw grid
ax.set_xticks(np.arange(-.5, W, 1), minor=True)
ax.set_yticks(np.arange(-.5, H, 1), minor=True)
ax.grid(which='minor', color='gray', linestyle='-', linewidth=1)
ax.tick_params(which='both', bottom=False, left=False, labelbottom=True, labelleft=True)
ax.set_xticks(range(W))
ax.set_yticks(range(H))
ax.set_title("Flood Fill (Recursive DFS)")

legend_text = (
    "Legend: white = empty(0), black = wall(1), yellow = filled(3), red = current cell"
)
msg_text = fig.text(0.02, 0.04, messages[0], fontsize=12, family="monospace", va="bottom")
legend_box = fig.text(0.02, 0.01, legend_text, fontsize=11, va="bottom")

step_text = ax.text(
    0.02, 1.03, f"Step 1 / {len(display_frames)}",
    transform=ax.transAxes, fontsize=12, ha="left", va="bottom"
)

def update(i):
    im.set_array(display_frames[i])
    msg_text.set_text(messages[i])
    step_text.set_text(f"Step {i+1} / {len(display_frames)}")
    return [im, msg_text, step_text]

ani = animation.FuncAnimation(
    fig, update, frames=len(display_frames), interval=600, blit=False, repeat=True
)

gif_path = "/mnt/data/flood_fill_detailed.gif"
mp4_path = "/mnt/data/flood_fill_detailed.mp4"

# Save GIF
ani.save(gif_path, writer="pillow", dpi=120)

# Try saving MP4 too
try:
    Writer = animation.writers["ffmpeg"]
    writer = Writer(fps=1.5, metadata=dict(artist="OpenAI"), bitrate=1800)
    ani.save(mp4_path, writer=writer, dpi=140)
    saved_mp4 = True
except Exception:
    saved_mp4 = False

plt.close(fig)

print(gif_path)
if saved_mp4:
    print(mp4_path)
