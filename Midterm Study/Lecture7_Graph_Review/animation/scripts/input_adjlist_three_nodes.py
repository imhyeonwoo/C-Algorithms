
import math
from PIL import Image, ImageDraw, ImageFont

out_path = "/mnt/data/input_adjlist_three_nodes.gif"

W, H = 2200, 1400
BG = "white"

code_lines = [
    'int x = name2int(vertex[0]);',
    't = (node *)malloc(sizeof(node));',
    't->vertex = name2int(vertex[1]);',
    't->next = a[x];',
    'a[x] = t;'
]

graph_positions = {
    "A": (240, 220),
    "B": (520, 140),
    "C": (520, 320),
}

array_origin = (90, 430)
a_row_y = 520
a_box_w, a_box_h = 150, 90

heap_origin = (1050, 330)
node_w, node_h = 340, 180
node1_pos = (1260, 470)   # B node
node2_pos = (1660, 470)   # C node

try:
    font_title = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 46)
    font_sub = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 34)
    font_code = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 30)
except:
    font_title = ImageFont.load_default()
    font_sub = ImageFont.load_default()
    font_code = ImageFont.load_default()

def center_text(draw, xy, text, font, fill="black"):
    bbox = draw.textbbox((0, 0), text, font=font)
    tw = bbox[2] - bbox[0]
    th = bbox[3] - bbox[1]
    draw.text((xy[0] - tw / 2, xy[1] - th / 2), text, font=font, fill=fill)

def draw_arrow(draw, p1, p2, fill="black", width=6):
    draw.line([p1, p2], fill=fill, width=width)
    angle = math.atan2(p2[1] - p1[1], p2[0] - p1[0])
    arrow_len = 22
    angle1 = angle + math.pi * 0.88
    angle2 = angle - math.pi * 0.88
    p3 = (p2[0] + arrow_len * math.cos(angle1), p2[1] + arrow_len * math.sin(angle1))
    p4 = (p2[0] + arrow_len * math.cos(angle2), p2[1] + arrow_len * math.sin(angle2))
    draw.polygon([p2, p3, p4], fill=fill)

def draw_graph(draw):
    draw.text((60, 34), "Adjacency List Insertion Example: 3 nodes (A, B, C)", font=font_title, fill="black")
    draw.text((60, 92), "We insert B into A's list first, then insert C into A's list.", font=font_sub, fill="black")
    draw.line([graph_positions["A"], graph_positions["B"]], fill="#D62828", width=8)
    draw.line([graph_positions["A"], graph_positions["C"]], fill="#2B6CB0", width=8)
    for label, pos in graph_positions.items():
        x, y = pos
        r = 42
        draw.ellipse((x-r, y-r, x+r, y+r), fill="#E8F1FF", outline="#2B6CB0", width=5)
        center_text(draw, pos, label, font_sub)

def draw_array(draw, aA_state="NULL"):
    draw.text((array_origin[0], array_origin[1]-70), "Adjacency array a[]", font=font_title, fill="black")
    draw.text((array_origin[0], array_origin[1]-18), "Each a[i] stores a head pointer.", font=font_sub, fill="black")
    labels = ["a[0] (A)", "a[1] (B)", "a[2] (C)", "a[3] (D)"]
    ptrs = [aA_state, "NULL", "NULL", "NULL"]
    anchors = {}
    for i, (lab, val) in enumerate(zip(labels, ptrs)):
        y = a_row_y + i*115
        draw.text((array_origin[0], y+22), lab, font=font_sub, fill="black")
        bx = array_origin[0] + 260
        draw.rectangle((bx, y, bx+a_box_w, y+a_box_h), fill="#F7FAFC", outline="#4A5568", width=4)
        center_text(draw, (bx+a_box_w/2, y+a_box_h/2), val, font_sub)
        anchors[i] = (bx+a_box_w, y+a_box_h/2)
    return anchors

def draw_node(draw, pos, vertex_val="?", next_val="?", emphasize=None, label="new node"):
    x, y = pos
    draw.rounded_rectangle((x, y, x+node_w, y+node_h), radius=18, fill="#FFF8DC", outline="#A16207", width=4)
    if emphasize == "vertex":
        draw.rectangle((x+6, y+6, x+164, y+174), fill="#FFE9A8")
        draw.rounded_rectangle((x, y, x+node_w, y+node_h), radius=18, outline="#A16207", width=4)
    elif emphasize == "next":
        draw.rectangle((x+176, y+6, x+334, y+174), fill="#FFE9A8")
        draw.rounded_rectangle((x, y, x+node_w, y+node_h), radius=18, outline="#A16207", width=4)
    draw.line((x+170, y, x+170, y+node_h), fill="#A16207", width=4)
    draw.text((x+26, y+24), "vertex", font=font_sub, fill="black")
    draw.text((x+206, y+24), "next", font=font_sub, fill="black")
    center_text(draw, (x+85, y+112), str(vertex_val), font=font_title)
    center_text(draw, (x+255, y+112), str(next_val), font=font_title)
    draw.text((x+70, y+196), label, font=font_sub, fill="black")
    return (x, y, x+node_w, y+node_h)

def draw_t(draw, target=None):
    tx, ty = 1050, 120
    draw.text((tx, ty), "Pointer variable t", font=font_title, fill="black")
    draw.rectangle((tx, ty+72, tx+170, ty+170), fill="#F7FAFC", outline="#4A5568", width=4)
    center_text(draw, (tx+85, ty+121), "t", font=font_title)
    if target is not None:
        draw_arrow(draw, (tx+170, ty+121), target, fill="#C53030", width=6)

def draw_code(draw, highlight_idx=None):
    code_origin = (70, 980)
    draw.text((code_origin[0], code_origin[1]-60), "Code execution", font=font_title, fill="black")
    draw.rounded_rectangle((55, code_origin[1], 2130, 1330), radius=18, outline="#CFCFCF", width=3, fill="#FAFAFA")
    for i, line in enumerate(code_lines):
        y = code_origin[1] + 28 + i*62
        if highlight_idx == i:
            draw.rounded_rectangle((75, y-6, 2100, y+42), radius=10, fill="#FFE9A8", outline="#E0B100")
        draw.text((95, y), f"{i+1}. {line}", font=font_code, fill="black")

def make_frame(caption, highlight_idx=None, show_b=False, show_c=False,
               t_target=None, aA_state="NULL",
               b_vertex="?", b_next="?", c_vertex="?", c_next="?",
               emphasize_b=None, emphasize_c=None,
               a_to=None, c_to_b=False, b_to_null=False):
    img = Image.new("RGB", (W, H), BG)
    draw = ImageDraw.Draw(img)

    draw_graph(draw)
    anchors = draw_array(draw, aA_state=aA_state)

    draw.text((heap_origin[0], heap_origin[1]-70), "Heap / dynamically allocated memory", font=font_title, fill="black")
    draw.text((heap_origin[0], heap_origin[1]-18), "Each malloc(sizeof(node)) creates one node here.", font=font_sub, fill="black")

    b_box = c_box = None
    if show_b:
        b_box = draw_node(draw, node1_pos, b_vertex, b_next, emphasize_b, label="node for B")
    if show_c:
        c_box = draw_node(draw, node2_pos, c_vertex, c_next, emphasize_c, label="node for C")

    draw_t(draw, target=t_target)
    draw_code(draw, highlight_idx=highlight_idx)

    draw.rounded_rectangle((50, 870, 2140, 930), radius=16, fill="#F4F4F4", outline="#D0D0D0")
    draw.text((80, 886), caption, font=font_sub, fill="black")

    if a_to == "B" and b_box:
        draw_arrow(draw, anchors[0], (node1_pos[0]-28, node1_pos[1]+90), fill="#2B6CB0", width=6)
    if a_to == "C" and c_box:
        draw_arrow(draw, anchors[0], (node2_pos[0]-28, node2_pos[1]+90), fill="#2B6CB0", width=6)
    if c_to_b and c_box and b_box:
        draw_arrow(draw, (node2_pos[0]+node_w, node2_pos[1]+112), (node1_pos[0]-25, node1_pos[1]+112), fill="#2F855A", width=6)
    if b_to_null and b_box:
        x1 = node1_pos[0] + node_w
        y1 = node1_pos[1] + 112
        draw_arrow(draw, (x1, y1), (x1+120, y1), fill="#2F855A", width=6)
        draw.text((x1+136, y1-22), "NULL", font=font_sub, fill="#2F855A")
    return img

frames = []
durations = []

frames.append(make_frame(
    "Initial state: A, B, C exist as graph vertices, but A's adjacency list is empty.",
    aA_state="NULL"
))
durations.append(2400)

frames.append(make_frame(
    "Insert edge AB (first half): x = name2int('A'). We will modify A's list.",
    highlight_idx=0,
    aA_state="NULL"
))
durations.append(2400)

frames.append(make_frame(
    "malloc creates one new node on the heap. Pointer t now points to it.",
    highlight_idx=1,
    show_b=True,
    t_target=(node1_pos[0]-28, node1_pos[1]+90),
    aA_state="NULL"
))
durations.append(2600)

frames.append(make_frame(
    "t->vertex stores 'B' in the new node.",
    highlight_idx=2,
    show_b=True,
    t_target=(node1_pos[0]-28, node1_pos[1]+90),
    aA_state="NULL",
    b_vertex="B", b_next="?",
    emphasize_b="vertex"
))
durations.append(2700)

frames.append(make_frame(
    "t->next = a[x]. Since A's list is empty now, next becomes NULL.",
    highlight_idx=3,
    show_b=True,
    t_target=(node1_pos[0]-28, node1_pos[1]+90),
    aA_state="NULL",
    b_vertex="B", b_next="NULL",
    emphasize_b="next",
    b_to_null=True
))
durations.append(2800)

frames.append(make_frame(
    "a[x] = t. Now A's head pointer points to the node containing B.",
    highlight_idx=4,
    show_b=True,
    t_target=(node1_pos[0]-28, node1_pos[1]+90),
    aA_state="ptr(B)",
    b_vertex="B", b_next="NULL",
    a_to="B",
    b_to_null=True
))
durations.append(3000)

frames.append(make_frame(
    "Next, insert edge AC (first half): again x = name2int('A'). We insert a new head node.",
    highlight_idx=0,
    show_b=True,
    aA_state="ptr(B)",
    b_vertex="B", b_next="NULL",
    a_to="B",
    b_to_null=True
))
durations.append(2600)

frames.append(make_frame(
    "malloc creates another new node. Pointer t now points to the new node for C.",
    highlight_idx=1,
    show_b=True, show_c=True,
    t_target=(node2_pos[0]-28, node2_pos[1]+90),
    aA_state="ptr(B)",
    b_vertex="B", b_next="NULL", c_vertex="?", c_next="?",
    a_to="B",
    b_to_null=True
))
durations.append(2800)

frames.append(make_frame(
    "t->vertex stores 'C' in the new node.",
    highlight_idx=2,
    show_b=True, show_c=True,
    t_target=(node2_pos[0]-28, node2_pos[1]+90),
    aA_state="ptr(B)",
    b_vertex="B", b_next="NULL", c_vertex="C", c_next="?",
    a_to="B",
    b_to_null=True,
    emphasize_c="vertex"
))
durations.append(2800)

frames.append(make_frame(
    "t->next = a[x]. This time a[x] already points to B, so C's next field stores the address of B.",
    highlight_idx=3,
    show_b=True, show_c=True,
    t_target=(node2_pos[0]-28, node2_pos[1]+90),
    aA_state="ptr(B)",
    b_vertex="B", b_next="NULL", c_vertex="C", c_next="ptr(B)",
    a_to="B",
    c_to_b=True,
    b_to_null=True,
    emphasize_c="next"
))
durations.append(3400)

frames.append(make_frame(
    "a[x] = t. Now A's head pointer is updated to C, so the list becomes C -> B -> NULL.",
    highlight_idx=4,
    show_b=True, show_c=True,
    t_target=(node2_pos[0]-28, node2_pos[1]+90),
    aA_state="ptr(C)",
    b_vertex="B", b_next="NULL", c_vertex="C", c_next="ptr(B)",
    a_to="C",
    c_to_b=True,
    b_to_null=True
))
durations.append(3600)

frames.append(make_frame(
    "Final result: A's adjacency list contains two nodes. The newest insertion becomes the head: C -> B -> NULL.",
    show_b=True, show_c=True,
    t_target=(node2_pos[0]-28, node2_pos[1]+90),
    aA_state="ptr(C)",
    b_vertex="B", b_next="NULL", c_vertex="C", c_next="ptr(B)",
    a_to="C",
    c_to_b=True,
    b_to_null=True
))
durations.append(3800)

frames[0].save(
    out_path,
    save_all=True,
    append_images=frames[1:],
    duration=durations,
    loop=0
)

print(f"Saved to {out_path}")
