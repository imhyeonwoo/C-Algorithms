import math
from PIL import Image, ImageDraw, ImageFont

out_path = "/mnt/data/input_adjlist_pointer_memory.gif"

W, H = 1500, 900
BG = "white"

code_lines = [
    'int x = name2int(vertex[0]);',
    't = (node *)malloc(sizeof(node));',
    't->vertex = name2int(vertex[1]);',
    't->next = a[x];',
    'a[x] = t;'
]

# Example: process only edge AB for the first insertion into A's list
vertex0 = "A"
vertex1 = "B"

# Visual positions
graph_A = (160, 180)
graph_B = (340, 180)

array_origin = (60, 300)   # adjacency array a[]
heap_origin = (760, 260)   # heap area
code_origin = (60, 560)

a_row_y = 360
a_box_w, a_box_h = 90, 54

heap_box_x, heap_box_y = 900, 330
node_w, node_h = 220, 120

try:
    font_title = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 28)
    font_sub = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 21)
    font_code = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 19)
except:
    font_title = ImageFont.load_default()
    font_sub = ImageFont.load_default()
    font_code = ImageFont.load_default()

def center_text(draw, xy, text, font, fill="black"):
    bbox = draw.textbbox((0, 0), text, font=font)
    tw = bbox[2] - bbox[0]
    th = bbox[3] - bbox[1]
    draw.text((xy[0] - tw / 2, xy[1] - th / 2), text, font=font, fill=fill)

def draw_arrow(draw, p1, p2, fill="black", width=3):
    draw.line([p1, p2], fill=fill, width=width)
    angle = math.atan2(p2[1] - p1[1], p2[0] - p1[0])
    arrow_len = 12
    angle1 = angle + math.pi * 0.85
    angle2 = angle - math.pi * 0.85
    p3 = (p2[0] + arrow_len * math.cos(angle1), p2[1] + arrow_len * math.sin(angle1))
    p4 = (p2[0] + arrow_len * math.cos(angle2), p2[1] + arrow_len * math.sin(angle2))
    draw.polygon([p2, p3, p4], fill=fill)

def draw_graph(draw):
    draw.text((50, 25), "Example: first half of edge AB", font=font_title, fill="black")
    draw.text((50, 62), "We only show the insertion of B into A's adjacency list.", font=font_sub, fill="black")
    draw.line([graph_A, graph_B], fill="#D62828", width=6)
    for label, pos in [("A", graph_A), ("B", graph_B)]:
        x, y = pos
        r = 30
        draw.ellipse((x-r, y-r, x+r, y+r), fill="#E8F1FF", outline="#2B6CB0", width=4)
        center_text(draw, pos, label, font_sub)

def draw_array(draw, aA_target=None):
    # a[0] for A only, and one extra row for others just for context
    draw.text((array_origin[0], array_origin[1]-50), "Adjacency array a[]", font=font_title, fill="black")
    draw.text((array_origin[0], array_origin[1]-16), "Each a[i] is a head pointer.", font=font_sub, fill="black")

    labels = ["a[0] (A)", "a[1] (B)", "a[2] (C)", "a[3] (D)"]
    for i, lab in enumerate(labels):
        y = a_row_y + i*70
        draw.text((array_origin[0], y+12), lab, font=font_sub, fill="black")
        bx = array_origin[0] + 180
        draw.rectangle((bx, y, bx+a_box_w, y+a_box_h), fill="#F7FAFC", outline="#4A5568", width=3)
        if i == 0:
            txt = "NULL" if aA_target is None else "ptr"
            center_text(draw, (bx+a_box_w/2, y+a_box_h/2), txt, font_sub)
        else:
            center_text(draw, (bx+a_box_w/2, y+a_box_h/2), "NULL", font_sub)
    return (array_origin[0] + 180 + a_box_w, a_row_y + a_box_h/2)

def draw_heap(draw, show_node=False, vertex_val=None, next_target="?", emphasize_field=None):
    draw.text((heap_origin[0], heap_origin[1]-50), "Heap / dynamically allocated memory", font=font_title, fill="black")
    draw.text((heap_origin[0], heap_origin[1]-16), "malloc(sizeof(node)) creates a node here.", font=font_sub, fill="black")

    if show_node:
        x, y = heap_box_x, heap_box_y
        draw.rounded_rectangle((x, y, x+node_w, y+node_h), radius=12, fill="#FFF8DC", outline="#A16207", width=3)
        draw.line((x+110, y, x+110, y+node_h), fill="#A16207", width=3)
        fill1 = "#FFE9A8" if emphasize_field == "vertex" else None
        fill2 = "#FFE9A8" if emphasize_field == "next" else None
        if fill1:
            draw.rectangle((x+4, y+4, x+106, y+116), fill=fill1)
            draw.rounded_rectangle((x, y, x+node_w, y+node_h), radius=12, outline="#A16207", width=3)
            draw.line((x+110, y, x+110, y+node_h), fill="#A16207", width=3)
        if fill2:
            draw.rectangle((x+114, y+4, x+216, y+116), fill=fill2)
            draw.rounded_rectangle((x, y, x+node_w, y+node_h), radius=12, outline="#A16207", width=3)
            draw.line((x+110, y, x+110, y+node_h), fill="#A16207", width=3)

        draw.text((x+18, y+16), "vertex", font=font_sub, fill="black")
        draw.text((x+136, y+16), "next", font=font_sub, fill="black")
        center_text(draw, (x+55, y+74), str(vertex_val) if vertex_val is not None else "?", font=font_title)
        center_text(draw, (x+165, y+74), next_target, font=font_title)

        draw.text((x+35, y+126), "new node", font=font_sub, fill="black")
        return (x, y, x+node_w, y+node_h)
    return None

def draw_t_pointer(draw, points_to_node=False):
    tx, ty = 760, 150
    draw.text((tx, ty), "Pointer variable t", font=font_title, fill="black")
    draw.rectangle((tx, ty+50, tx+100, ty+105), fill="#F7FAFC", outline="#4A5568", width=3)
    center_text(draw, (tx+50, ty+77), "t", font=font_title)
    if points_to_node:
        draw_arrow(draw, (tx+100, ty+77), (heap_box_x-20, heap_box_y+60), fill="#C53030", width=4)

def draw_code(draw, highlight_idx=None):
    draw.text((code_origin[0], code_origin[1]-40), "Code execution", font=font_title, fill="black")
    draw.rounded_rectangle((45, code_origin[1], 1430, 835), radius=14, outline="#CFCFCF", width=2, fill="#FAFAFA")
    for i, line in enumerate(code_lines):
        y = code_origin[1] + 22 + i*48
        if highlight_idx == i:
            draw.rounded_rectangle((55, y-4, 1410, y+30), radius=6, fill="#FFE9A8", outline="#E0B100")
        draw.text((70, y), f"{i+1}. {line}", font=font_code, fill="black")

def make_frame(caption, highlight_idx=None, show_node=False, t_points=False, vertex_val=None, next_target="?", aA_target=None, emphasize_field=None, draw_next_arrow=None):
    img = Image.new("RGB", (W, H), BG)
    draw = ImageDraw.Draw(img)

    draw_graph(draw)
    aA_anchor = draw_array(draw, aA_target=aA_target)
    node_box = draw_heap(draw, show_node=show_node, vertex_val=vertex_val, next_target=next_target, emphasize_field=emphasize_field)
    draw_t_pointer(draw, points_to_node=t_points)
    draw_code(draw, highlight_idx=highlight_idx)

    # caption
    draw.rounded_rectangle((35, 500, 1440, 545), radius=12, fill="#F4F4F4", outline="#D0D0D0")
    draw.text((55, 512), caption, font=font_sub, fill="black")

    # optional arrows
    if node_box and draw_next_arrow == "to_null":
        x1 = heap_box_x + 220
        y1 = heap_box_y + 74
        draw_arrow(draw, (x1, y1), (x1+90, y1), fill="#2F855A", width=4)
        draw.text((x1+98, y1-14), "NULL", font=font_sub, fill="#2F855A")
    if node_box and draw_next_arrow == "from_a_to_node":
        bx = array_origin[0] + 180 + a_box_w
        by = a_row_y + a_box_h/2
        draw_arrow(draw, (bx, by), (heap_box_x-25, heap_box_y+60), fill="#2B6CB0", width=4)

    return img

frames = []
durations = []

frames.append(make_frame(
    "Initial state: a[0] for A is NULL. No adjacency node exists yet.",
    highlight_idx=None,
    show_node=False,
    t_points=False,
    aA_target=None
))
durations.append(2200)

frames.append(make_frame(
    "1) x = name2int(vertex[0]) converts 'A' to its array index. So x points to A's row in a[].",
    highlight_idx=0,
    show_node=False,
    t_points=False,
    aA_target=None
))
durations.append(2400)

frames.append(make_frame(
    "2) t = (node *)malloc(sizeof(node)) allocates one new node on the heap.",
    highlight_idx=1,
    show_node=True,
    t_points=True,
    vertex_val="?",
    next_target="?",
    aA_target=None
))
durations.append(2600)

frames.append(make_frame(
    "Now t holds the address of that new node. So t points to the heap box.",
    highlight_idx=1,
    show_node=True,
    t_points=True,
    vertex_val="?",
    next_target="?",
    aA_target=None
))
durations.append(2400)

frames.append(make_frame(
    "3) t->vertex = name2int(vertex[1]) stores 'B' inside the vertex field of the new node.",
    highlight_idx=2,
    show_node=True,
    t_points=True,
    vertex_val="B",
    next_target="?",
    aA_target=None,
    emphasize_field="vertex"
))
durations.append(2800)

frames.append(make_frame(
    "4) t->next = a[x]. Right now a[x] is NULL, so the next field becomes NULL.",
    highlight_idx=3,
    show_node=True,
    t_points=True,
    vertex_val="B",
    next_target="NULL",
    aA_target=None,
    emphasize_field="next",
    draw_next_arrow="to_null"
))
durations.append(3000)

frames.append(make_frame(
    "This means the new node does not point to another node yet. It is currently the only node in the list.",
    highlight_idx=3,
    show_node=True,
    t_points=True,
    vertex_val="B",
    next_target="NULL",
    aA_target=None,
    draw_next_arrow="to_null"
))
durations.append(2600)

frames.append(make_frame(
    "5) a[x] = t copies the address stored in t into a[0]. Now A's head pointer points to the new node.",
    highlight_idx=4,
    show_node=True,
    t_points=True,
    vertex_val="B",
    next_target="NULL",
    aA_target="ptr",
    draw_next_arrow="from_a_to_node"
))
durations.append(3200)

frames.append(make_frame(
    "Final picture: a[0] points to the new node, the node stores B, and next is NULL.",
    highlight_idx=None,
    show_node=True,
    t_points=True,
    vertex_val="B",
    next_target="NULL",
    aA_target="ptr",
    draw_next_arrow="from_a_to_node"
))
durations.append(3400)

frames[0].save(
    out_path,
    save_all=True,
    append_images=frames[1:],
    duration=durations,
    loop=0
)

print(f"Saved to {out_path}")