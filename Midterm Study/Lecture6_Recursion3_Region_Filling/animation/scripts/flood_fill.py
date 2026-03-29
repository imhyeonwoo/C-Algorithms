# Create a simple flood fill animation GIF using matplotlib

import numpy as np
import matplotlib.pyplot as plt
import matplotlib.animation as animation

# Canvas
canvas = np.array([
    [0,0,0,0,0,0,0],
    [0,0,1,1,1,0,0],
    [0,1,0,0,0,1,0],
    [0,1,0,0,0,1,0],
    [0,1,0,0,1,0,0],
    [0,0,1,1,1,0,0],
    [0,0,0,0,0,0,0]
])

frames = []

def flood_fill(x, y):
    if x < 0 or x >= 7 or y < 0 or y >= 7:
        return
    if canvas[y][x] != 0:
        return
    
    canvas[y][x] = 3
    frames.append(canvas.copy())
    
    flood_fill(x-1, y)
    flood_fill(x+1, y)
    flood_fill(x, y-1)
    flood_fill(x, y+1)

# Run flood fill
flood_fill(3,3)

# Plot animation
fig, ax = plt.subplots()
im = ax.imshow(frames[0])

def update(frame):
    im.set_array(frame)
    return [im]

ani = animation.FuncAnimation(fig, update, frames=frames, interval=300, blit=True)

gif_path = "/mnt/data/flood_fill.gif"
ani.save(gif_path, writer='pillow')

gif_path