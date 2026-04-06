import math
from PIL import Image, ImageDraw, ImageFont

out_path = "/mnt/data/input_adjlist_animation_slow_code_english.gif"

W, H = 1450, 900
BG = "white"

nodes = ["A", "B", "C", "D"]
node_positions = {
    "A": (220, 180),
    "B": (430, 180),
    "C": (220, 420),
    "D": (430, 420),
}
edges = [("A", "B"), ("A", "C"), ("B", "D")]

code_lines = [
    'void input_adjlist(node *a[], int *V, int *E) {',
    '    char vertex[3];',
    '    node *t;',
    '    printf("Input number of Node & Edge : ");',
    '    scanf("%d %d", V, E);',
    '',
    '    for (int i = 0; i < *V; i++)',
    '        a[i] = NULL;',
    '',
    '    for (int i = 0; i < *E; i++) {',
    '        printf("Input two node consist of edge -> ");',
    '        scanf("%s", vertex);',
    '',
    '        int x = name2int(vertex[0]);',
    '        t = (node *)malloc(sizeof(node));',
    '        t->vertex = name2int(vertex[1]);',
    '        t->next = a[x];',
    '        a[x] = t;',
    '',
    '        x = name2int(vertex[1]);',
    '        t = (node *)malloc(sizeof(node));',
    '        t->vertex = name2int(vertex[0]);',
    '        t->next = a[x];',
    '        a[x] = t;',
    '    }',
    '}'
]

try:
    font_title = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 28)
    font_sub = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf", 21)
    font_code = ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf", 18)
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

def draw_node(draw, name, pos, highlight=False):
    x, y = pos
    r = 34
    fill = "#FFF3B0" if highlight else "#E8F1FF"
    outline = "#D97706" if highlight else "#2B6CB0"
    draw.ellipse((x-r, y-r, x+r, y+r), fill=fill, outline=outline, width=4)
    center_text(draw, (x, y), name, font_sub)

def draw_graph(draw, highlight_edge=None):
    draw.text((35, 25), "Graph Example", font=font_title, fill="black")
    draw.text((35, 62), "Input edge order: AB, AC, BD", font=font_sub, fill="black")
    for e in edges:
        p1 = node_positions[e[0]]
        p2 = node_positions[e[1]]
        color = "#D62828" if highlight_edge == e else "#7A7A7A"
        width = 8 if highlight_edge == e else 4
        draw.line([p1, p2], fill=color, width=width)
    hl = set(highlight_edge) if highlight_edge else set()
    for n in nodes:
        draw_node(draw, n, node_positions[n], highlight=(n in hl))

def draw_list_node(draw, x, y, label, highlight=False):
    w, h = 60, 40
    fill = "#FFE5E5" if highlight else "#F7FAFC"
    outline = "#C53030" if highlight else "#4A5568"
    draw.rectangle((x, y, x+w, y+h), fill=fill, outline=outline, width=3)
    center_text(draw, (x + w/2, y + h/2), label, font_sub)

def draw_null(draw, x, y):
    draw.text((x, y+7), "NULL", font=font_sub, fill="#555555")

def draw_adj_lists(draw, adj_state, active_vertex=None):
    start_x = 610
    draw.text((start_x, 25), "Adjacency List State", font=font_title, fill="black")
    draw.text((start_x, 62), "Each new node is inserted at the head", font=font_sub, fill="black")
    row_y0 = 150
    row_gap = 115
    box_gap = 96
    for i, n in enumerate(nodes):
        y = row_y0 + i * row_gap
        draw.text((start_x, y+7), f"{n}", font=font_sub, fill="black")
        draw.text((start_x+42, y+7), "->", font=font_sub, fill="black")
        x = start_x + 96
        lst = adj_state[n]
        if not lst:
            draw_null(draw, x, y)
        else:
            for j, v in enumerate(lst):
                hi = (active_vertex == n and j == 0)
                draw_list_node(draw, x + j*box_gap, y, v, highlight=hi)
                if j < len(lst) - 1:
                    draw_arrow(draw, (x + j*box_gap + 60, y + 20), (x + (j+1)*box_gap - 10, y + 20), width=3)
            draw_arrow(draw, (x + (len(lst)-1)*box_gap + 60, y + 20), (x + (len(lst)-1)*box_gap + 84, y + 20), width=3)
            draw_null(draw, x + (len(lst)-1)*box_gap + 92, y)

def draw_code(draw, highlight_lines=None):
    if highlight_lines is None:
        highlight_lines = []
    x0, y0 = 35, 560
    draw.text((x0, y0-42), "Code Execution", font=font_title, fill="black")
    draw.rounded_rectangle((25, y0-5, 1420, 860), radius=14, outline="#CFCFCF", width=2, fill="#FAFAFA")
    line_h = 28
    for i, line in enumerate(code_lines):
        y = y0 + i * line_h
        if i in highlight_lines:
            draw.rounded_rectangle((32, y-1, 1412, y+24), radius=6, fill="#FFE9A8", outline="#E0B100")
        draw.text((42, y), f"{i+1:>2}  {line}", font=font_code, fill="black")

def make_frame(step_text, adj_state, highlight_edge=None, active_vertex=None, highlight_lines=None):
    img = Image.new("RGB", (W, H), BG)
    draw = ImageDraw.Draw(img)
    draw_graph(draw, highlight_edge=highlight_edge)
    draw_adj_lists(draw, adj_state, active_vertex=active_vertex)
    draw_code(draw, highlight_lines=highlight_lines)
    draw.rounded_rectangle((20, 500, 1420, 545), radius=12, fill="#F4F4F4", outline="#D0D0D0")
    draw.text((35, 512), step_text, font=font_sub, fill="black")
    return img

frames = []
durations = []
adj = {n: [] for n in nodes}

frames.append(make_frame(
    "Start: read V=4 and E=3 with scanf, then initialize every a[i] to NULL.",
    {k: v[:] for k, v in adj.items()},
    highlight_lines=[4, 6, 7]
))
durations.append(2400)

for idx, n in enumerate(nodes):
    frames.append(make_frame(
        f"Initialization: set a[{idx}] (the head pointer for {n}) to NULL. No linked list exists yet.",
        {k: v[:] for k, v in adj.items()},
        highlight_lines=[6, 7]
    ))
    durations.append(1800)

for u, v in edges:
    frames.append(make_frame(
        f'Read one edge with scanf(\"%s\", vertex): \"{u}{v}\". So vertex[0]={u} and vertex[1]={v}.',
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        highlight_lines=[9, 10, 11]
    ))
    durations.append(2400)

    frames.append(make_frame(
        f"1) Run x = name2int(vertex[0]). Now x is the array index for vertex {u}.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        highlight_lines=[13]
    ))
    durations.append(2000)

    frames.append(make_frame(
        "2) Run t = (node *)malloc(sizeof(node)). Allocate one new node on the heap and let t point to it.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        highlight_lines=[14]
    ))
    durations.append(2200)

    frames.append(make_frame(
        f"3) Run t->vertex = name2int(vertex[1]). Store {v} inside the new node.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        highlight_lines=[15]
    ))
    durations.append(2200)

    frames.append(make_frame(
        f"4) Run t->next = a[x]. Make the new node point to the current head of {u}'s list.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        highlight_lines=[16]
    ))
    durations.append(2400)

    adj[u] = [v] + adj[u]
    frames.append(make_frame(
        f"5) Run a[x] = t. Update the head pointer, so {v} is inserted at the front of {u}'s list.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        active_vertex=u,
        highlight_lines=[17]
    ))
    durations.append(2600)

    frames.append(make_frame(
        f"Because this is an undirected graph, do the symmetric insertion too: add {u} to {v}'s list.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        highlight_lines=[19]
    ))
    durations.append(2200)

    frames.append(make_frame(
        f"6) Run x = name2int(vertex[1]). Now x is the array index for vertex {v}.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        highlight_lines=[19]
    ))
    durations.append(2000)

    frames.append(make_frame(
        "7) Run malloc again. One undirected edge needs two list nodes, one for each direction.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        highlight_lines=[20]
    ))
    durations.append(2200)

    frames.append(make_frame(
        f"8) Run t->vertex = name2int(vertex[0]). Store {u} inside the new node.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        highlight_lines=[21]
    ))
    durations.append(2200)

    frames.append(make_frame(
        f"9) Run t->next = a[x]. Make the new node point to the current head of {v}'s list.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        highlight_lines=[22]
    ))
    durations.append(2400)

    adj[v] = [u] + adj[v]
    frames.append(make_frame(
        f"10) Run a[x] = t. Update the head pointer, so the edge {u}-{v} is stored in both directions.",
        {k: vv[:] for k, vv in adj.items()},
        highlight_edge=(u, v),
        active_vertex=v,
        highlight_lines=[23]
    ))
    durations.append(2800)

frames.append(make_frame(
    "Final state: because each insertion is done at the head, later inputs appear earlier in the list. That is why A becomes C -> B.",
    {k: v[:] for k, v in adj.items()},
    highlight_lines=[16, 17, 22, 23]
))
durations.append(3200)

frames[0].save(
    out_path,
    save_all=True,
    append_images=frames[1:],
    duration=durations,
    loop=0
)

print(f"Saved to {out_path}")