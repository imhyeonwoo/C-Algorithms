
import math
from PIL import Image, ImageDraw, ImageFont

out_path = "/mnt/data/print_adjlist_traversal.gif"

W, H = 1700, 1100
BG = "white"

code_lines = [
    'void print_adjlist(node *a[], int V) {',
    '    node *temp;',
    '    for (int i = 0; i < V; i++) {',
    '        printf("%c", int2name(i));',
    '        temp = a[i];',
    '        while (temp != NULL) {',
    '            printf("%3c", int2name(temp->vertex));',
    '            temp = temp->next;',
    '        }',
    '        printf("\\n");',
    '    }',
    '}'
]

# adjacency list to visualize
# A : C, B
# B : A
# C : D, A
# D : A

rows = ['A', 'B', 'C', 'D']
list_data = {
    'A': ['C', 'B'],
    'B': ['A'],
    'C': ['D', 'A'],
    'D': ['A'],
}

try:
    font_title = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 28)
    font_sub = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 21)
    font_code = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 18)
    font_big = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 24)
except:
    font_title = ImageFont.load_default()
    font_sub = ImageFont.load_default()
    font_code = ImageFont.load_default()
    font_big = ImageFont.load_default()

array_x = 80
array_y = 190
row_gap = 120
ptr_box_w = 95
ptr_box_h = 56

node_w = 180
node_h = 84
first_node_x = 420
node_gap = 40

output_x = 80
output_y = 760

temp_box = (1180, 120, 1280, 175)

def center_text(draw, xy, text, font, fill="black"):
    bbox = draw.textbbox((0, 0), text, font=font)
    tw = bbox[2] - bbox[0]
    th = bbox[3] - bbox[1]
    draw.text((xy[0]-tw/2, xy[1]-th/2), text, font=font, fill=fill)

def draw_arrow(draw, p1, p2, fill="black", width=3):
    draw.line([p1, p2], fill=fill, width=width)
    angle = math.atan2(p2[1]-p1[1], p2[0]-p1[0])
    arrow_len = 12
    a1 = angle + math.pi * 0.85
    a2 = angle - math.pi * 0.85
    p3 = (p2[0] + arrow_len * math.cos(a1), p2[1] + arrow_len * math.sin(a1))
    p4 = (p2[0] + arrow_len * math.cos(a2), p2[1] + arrow_len * math.sin(a2))
    draw.polygon([p2, p3, p4], fill=fill)

def row_y(idx):
    return array_y + idx * row_gap

def node_pos(row_idx, node_idx):
    x = first_node_x + node_idx * (node_w + node_gap)
    y = row_y(row_idx) - 14
    return (x, y)

def draw_header(draw):
    draw.text((50, 24), "print_adjlist() traversal visualization", font=font_title, fill="black")
    draw.text((50, 62), "Adjacency lists: A:C,B   B:A   C:D,A   D:A", font=font_sub, fill="black")

def draw_code(draw, highlight_idx=None):
    code_origin = (50, 860)
    draw.text((code_origin[0], code_origin[1]-40), "Code execution", font=font_title, fill="black")
    draw.rounded_rectangle((40, code_origin[1], 1640, 1070), radius=14, outline="#CFCFCF", width=2, fill="#FAFAFA")
    for i, line in enumerate(code_lines):
        y = code_origin[1] + 16 + i*16
        if highlight_idx == i:
            draw.rounded_rectangle((50, y-2, 1625, y+18), radius=5, fill="#FFE9A8", outline="#E0B100")
        draw.text((65, y), line, font=font_code, fill="black")

def draw_temp(draw, target=None, label="temp"):
    x1, y1, x2, y2 = temp_box
    draw.text((x1, y1-40), "Pointer variable", font=font_title, fill="black")
    draw.rectangle((x1, y1, x2, y2), fill="#F7FAFC", outline="#4A5568", width=3)
    center_text(draw, ((x1+x2)//2, (y1+y2)//2), label, font_big)
    if target is not None:
        draw_arrow(draw, (x2, (y1+y2)//2), target, fill="#C53030", width=4)

def draw_adjlist(draw, active_row=None, temp_target=None, highlight_node=None):
    draw.text((array_x, 130), "Adjacency list memory layout", font=font_title, fill="black")

    row_anchors = {}
    node_centers = {}

    for i, row in enumerate(rows):
        y = row_y(i)

        if active_row == row:
            draw.rounded_rectangle((55, y-18, 1120, y+82), radius=14, fill="#EEF6FF", outline="#9CC2F0", width=3)

        # row label
        draw.text((array_x, y+10), f"a[{i}] ({row})", font=font_sub, fill="black")

        # head pointer box
        bx = array_x + 140
        draw.rectangle((bx, y, bx+ptr_box_w, y+ptr_box_h), fill="#F7FAFC", outline="#4A5568", width=3)
        head_exists = len(list_data[row]) > 0
        center_text(draw, (bx+ptr_box_w/2, y+ptr_box_h/2), "ptr" if head_exists else "NULL", font_sub)
        row_anchors[row] = (bx+ptr_box_w, y+ptr_box_h/2)

        # linked nodes
        prev_right = None
        for j, v in enumerate(list_data[row]):
            nx, ny = node_pos(i, j)
            fill = "#FFF8DC"
            outline = "#A16207"
            if highlight_node == (row, j):
                fill = "#FFE9A8"
                outline = "#C05621"

            draw.rounded_rectangle((nx, ny, nx+node_w, ny+node_h), radius=12, fill=fill, outline=outline, width=3)
            draw.line((nx+90, ny, nx+90, ny+node_h), fill=outline, width=3)
            draw.text((nx+14, ny+10), "vertex", font=font_sub, fill="black")
            draw.text((nx+106, ny+10), "next", font=font_sub, fill="black")
            center_text(draw, (nx+45, ny+52), v, font_big)
            next_text = "NULL" if j == len(list_data[row]) - 1 else "ptr"
            center_text(draw, (nx+135, ny+52), next_text, font_big)

            node_centers[(row, j)] = (nx+node_w/2, ny+node_h/2)

            if j == 0:
                draw_arrow(draw, row_anchors[row], (nx-18, ny+node_h/2), fill="#2B6CB0", width=4)
            if prev_right is not None:
                draw_arrow(draw, prev_right, (nx-18, ny+node_h/2), fill="#2F855A", width=4)
            prev_right = (nx+node_w, ny+node_h/2)

        if len(list_data[row]) > 0:
            # NULL after last node
            draw.text((prev_right[0] + 24, prev_right[1] - 14), "NULL", font=font_sub, fill="#2F855A")
            draw_arrow(draw, prev_right, (prev_right[0]+16, prev_right[1]), fill="#2F855A", width=4)

    if temp_target is not None:
        draw_temp(draw, target=temp_target)
    else:
        draw_temp(draw, target=None)

def draw_output(draw, output_lines, current_i=None):
    draw.text((output_x, output_y-42), "Console output being built", font=font_title, fill="black")
    draw.rounded_rectangle((50, output_y, 1640, 830), radius=14, fill="#F9F9F9", outline="#D0D0D0", width=2)

    for idx, row_name in enumerate(rows):
        y = output_y + 18 + idx*56
        prefix = ">> " if current_i == idx else "   "
        text = prefix + output_lines.get(row_name, "")
        if current_i == idx:
            draw.rounded_rectangle((60, y-4, 820, y+30), radius=8, fill="#EAF7EA", outline="#8BC48B")
        draw.text((78, y), text, font=font_big, fill="black")

def make_frame(caption, highlight_idx=None, active_row=None, output_lines=None,
               temp_target=None, highlight_node=None, current_i=None):
    if output_lines is None:
        output_lines = {}
    img = Image.new("RGB", (W, H), BG)
    draw = ImageDraw.Draw(img)

    draw_header(draw)
    draw_adjlist(draw, active_row=active_row, temp_target=temp_target, highlight_node=highlight_node)

    draw.rounded_rectangle((40, 700, 1640, 742), radius=12, fill="#F4F4F4", outline="#D0D0D0")
    draw.text((60, 710), caption, font=font_sub, fill="black")

    draw_output(draw, output_lines, current_i=current_i)
    draw_code(draw, highlight_idx=highlight_idx)
    return img

frames = []
durations = []

# Precomputed outputs as the function runs
outputs0 = {}
outputs1 = {'A': 'A'}
outputs2 = {'A': 'A  C'}
outputs3 = {'A': 'A  C  B'}
outputs4 = {'A': 'A  C  B', 'B': 'B'}
outputs5 = {'A': 'A  C  B', 'B': 'B  A'}
outputs6 = {'A': 'A  C  B', 'B': 'B  A', 'C': 'C'}
outputs7 = {'A': 'A  C  B', 'B': 'B  A', 'C': 'C  D'}
outputs8 = {'A': 'A  C  B', 'B': 'B  A', 'C': 'C  D  A'}
outputs9 = {'A': 'A  C  B', 'B': 'B  A', 'C': 'C  D  A', 'D': 'D'}
outputs10 = {'A': 'A  C  B', 'B': 'B  A', 'C': 'C  D  A', 'D': 'D  A'}

# initial
frames.append(make_frame(
    "Initial picture of the adjacency list before print_adjlist() starts.",
    highlight_idx=None,
    active_row=None,
    output_lines=outputs0
))
durations.append(2200)

# i = A
frames.append(make_frame(
    'for-loop starts with i = 0, so int2name(i) = A. First, printf("%c", A).',
    highlight_idx=3,
    active_row='A',
    output_lines=outputs1,
    current_i=0
))
durations.append(2400)

frames.append(make_frame(
    "temp = a[i], so temp points to the head node of A's list (node C).",
    highlight_idx=4,
    active_row='A',
    output_lines=outputs1,
    temp_target=(node_pos(0,0)[0]-18, node_pos(0,0)[1]+node_h/2),
    highlight_node=('A',0),
    current_i=0
))
durations.append(2600)

frames.append(make_frame(
    "while(temp != NULL): print temp->vertex, so C is appended to A's output line.",
    highlight_idx=6,
    active_row='A',
    output_lines=outputs2,
    temp_target=(node_pos(0,0)[0]-18, node_pos(0,0)[1]+node_h/2),
    highlight_node=('A',0),
    current_i=0
))
durations.append(2600)

frames.append(make_frame(
    "temp = temp->next, so temp moves from C node to B node.",
    highlight_idx=7,
    active_row='A',
    output_lines=outputs2,
    temp_target=(node_pos(0,1)[0]-18, node_pos(0,1)[1]+node_h/2),
    highlight_node=('A',1),
    current_i=0
))
durations.append(2600)

frames.append(make_frame(
    "Again inside while-loop: print temp->vertex, so B is appended.",
    highlight_idx=6,
    active_row='A',
    output_lines=outputs3,
    temp_target=(node_pos(0,1)[0]-18, node_pos(0,1)[1]+node_h/2),
    highlight_node=('A',1),
    current_i=0
))
durations.append(2500)

frames.append(make_frame(
    "temp = temp->next now becomes NULL, so A's while-loop ends and newline is printed.",
    highlight_idx=9,
    active_row='A',
    output_lines=outputs3,
    temp_target=None,
    current_i=0
))
durations.append(2600)

# i = B
frames.append(make_frame(
    'Next i = 1, so we print "B" first.',
    highlight_idx=3,
    active_row='B',
    output_lines=outputs4,
    current_i=1
))
durations.append(2200)

frames.append(make_frame(
    "temp = a[i], so temp points to B's head node (node A).",
    highlight_idx=4,
    active_row='B',
    output_lines=outputs4,
    temp_target=(node_pos(1,0)[0]-18, node_pos(1,0)[1]+node_h/2),
    highlight_node=('B',0),
    current_i=1
))
durations.append(2400)

frames.append(make_frame(
    "print temp->vertex, so A is appended to B's line. Then temp becomes NULL.",
    highlight_idx=6,
    active_row='B',
    output_lines=outputs5,
    temp_target=(node_pos(1,0)[0]-18, node_pos(1,0)[1]+node_h/2),
    highlight_node=('B',0),
    current_i=1
))
durations.append(2600)

# i = C
frames.append(make_frame(
    'Next i = 2, so we print "C" first.',
    highlight_idx=3,
    active_row='C',
    output_lines=outputs6,
    current_i=2
))
durations.append(2200)

frames.append(make_frame(
    "temp = a[i], so temp points to C's head node (node D).",
    highlight_idx=4,
    active_row='C',
    output_lines=outputs6,
    temp_target=(node_pos(2,0)[0]-18, node_pos(2,0)[1]+node_h/2),
    highlight_node=('C',0),
    current_i=2
))
durations.append(2400)

frames.append(make_frame(
    "print temp->vertex, so D is appended to C's line.",
    highlight_idx=6,
    active_row='C',
    output_lines=outputs7,
    temp_target=(node_pos(2,0)[0]-18, node_pos(2,0)[1]+node_h/2),
    highlight_node=('C',0),
    current_i=2
))
durations.append(2400)

frames.append(make_frame(
    "temp = temp->next, so temp moves from D node to A node.",
    highlight_idx=7,
    active_row='C',
    output_lines=outputs7,
    temp_target=(node_pos(2,1)[0]-18, node_pos(2,1)[1]+node_h/2),
    highlight_node=('C',1),
    current_i=2
))
durations.append(2500)

frames.append(make_frame(
    "print temp->vertex again, so A is appended. Then temp becomes NULL.",
    highlight_idx=6,
    active_row='C',
    output_lines=outputs8,
    temp_target=(node_pos(2,1)[0]-18, node_pos(2,1)[1]+node_h/2),
    highlight_node=('C',1),
    current_i=2
))
durations.append(2600)

# i = D
frames.append(make_frame(
    'Next i = 3, so we print "D" first.',
    highlight_idx=3,
    active_row='D',
    output_lines=outputs9,
    current_i=3
))
durations.append(2200)

frames.append(make_frame(
    "temp = a[i], so temp points to D's head node (node A).",
    highlight_idx=4,
    active_row='D',
    output_lines=outputs9,
    temp_target=(node_pos(3,0)[0]-18, node_pos(3,0)[1]+node_h/2),
    highlight_node=('D',0),
    current_i=3
))
durations.append(2400)

frames.append(make_frame(
    "print temp->vertex, so A is appended to D's line. Then temp becomes NULL.",
    highlight_idx=6,
    active_row='D',
    output_lines=outputs10,
    temp_target=(node_pos(3,0)[0]-18, node_pos(3,0)[1]+node_h/2),
    highlight_node=('D',0),
    current_i=3
))
durations.append(2600)

frames.append(make_frame(
    "Final console output produced by print_adjlist().",
    highlight_idx=None,
    active_row=None,
    output_lines=outputs10,
    current_i=None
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
