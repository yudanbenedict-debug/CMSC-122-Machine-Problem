"""Pour Logic - PR1 Part 2 GUI storyboard generator (simple-shape mockups).
Edit the FRAMES section at the bottom to change content. Run: python3 storyboard.py out.pdf
"""
import sys
from collections import deque
from reportlab.pdfgen import canvas
from reportlab.lib.pagesizes import letter, landscape
from reportlab.lib.colors import HexColor, white, black
from reportlab.lib.utils import simpleSplit

PW, PH = landscape(letter)
CAP = 4
COL = {"R": HexColor("#E04B4B"), "G": HexColor("#3FAE5A"), "B": HexColor("#3D6FD6")}
NAME = {"R": "red", "G": "green", "B": "blue"}
INK = HexColor("#222222"); GREY = HexColor("#888888"); LIGHT = HexColor("#EEEEEE")
WIN_BG = HexColor("#F7F7F2"); SEL = HexColor("#F2B705"); BAD = HexColor("#D62828"); OK = HexColor("#2A9D8F")

# ---------------- puzzle logic (for consistent, real states) ----------------
def top_run(t):
    if not t: return None, 0
    c, n = t[-1], 0
    for x in reversed(t):
        if x != c: break
        n += 1
    return c, n

def can_pour(s, i, j):
    a, b = s[i], s[j]
    if i == j or not a: return False, "empty"
    if len(b) >= CAP: return False, "full"
    if b and b[-1] != a[-1]: return False, "color"
    return True, ""

def pour(s, i, j):
    s = [list(t) for t in s]
    c, n = top_run(s[i]); n = min(n, CAP - len(s[j]))
    for _ in range(n): s[j].append(s[i].pop())
    return tuple(tuple(t) for t in s)

def solved(s):
    return all(len(t) == 0 or (len(t) == CAP and len(set(t)) == 1) for t in s)

def bfs(start):
    q, parent = deque([start]), {start: None}
    while q:
        s = q.popleft()
        if solved(s):
            path = []
            while parent[s]:
                p, mv = parent[s]; path.append(mv); s = p
            return path[::-1]
        for i in range(len(s)):
            for j in range(len(s)):
                if can_pour(s, i, j)[0]:
                    n = pour(s, i, j)
                    if n not in parent:
                        parent[n] = (s, (i, j)); q.append(n)
    return None

def T(*tubes): return tuple(tuple(x) for x in tubes)

START = T("RGBR", "GBRG", "BRGB", "", "")
PLAYER_MOVES = [(0, 3), (1, 4), (2, 0), (1, 3)]   # 1->4, 2->5, 3->1, 2->4
states = [START]
for m in PLAYER_MOVES: states.append(pour(states[-1], *m))
MID = states[-1]
SOL = bfs(MID)
OPT_START = bfs(START)
sol_states = [MID]
for m in SOL: sol_states.append(pour(sol_states[-1], *m))
mv = lambda m: f"{m[0]+1} -> {m[1]+1}"

# ---------------- drawing helpers ----------------
def text(c, x, y, s, size=11, font="Helvetica", color=INK, anchor="l"):
    c.setFont(font, size); c.setFillColor(color)
    {"l": c.drawString, "c": c.drawCentredString, "r": c.drawRightString}[anchor](x, y, s)

def para(c, x, y, w, s, size=10.5, font="Helvetica", color=INK, lead=1.35):
    for line in s.split("\n"):
        for l in simpleSplit(line, font, size, w) or [""]:
            text(c, x, y, l, size, font, color); y -= size * lead
    return y

def button(c, x, y, w, h, label, active=False, size=10):
    c.setLineWidth(1.2); c.setStrokeColor(INK)
    c.setFillColor(SEL if active else white)
    c.roundRect(x, y, w, h, 4, fill=1, stroke=1)
    text(c, x + w / 2, y + h / 2 - size * 0.35, label, size, "Helvetica-Bold", anchor="c")

def cursor(c, x, y, s=1.0):
    p = c.beginPath()
    pts = [(0, 0), (0, -18), (5, -13), (9, -21), (12, -19.5), (8, -12), (14, -12)]
    p.moveTo(x, y)
    for dx, dy in pts[1:]: p.lineTo(x + dx * s, y + dy * s)
    p.close(); c.setFillColor(white); c.setStrokeColor(black); c.setLineWidth(1)
    c.drawPath(p, fill=1, stroke=1)

def tube(c, x, y, t, label, s=1.0, sel=False, bad=False, good=False):
    """x,y = bottom-left of tube. Returns top-center point."""
    bw, pad = 30 * s, 4 * s
    w, h = bw + 2 * pad, CAP * bw + 2 * pad + 8 * s
    if sel: y += 16 * s
    for k, col in enumerate(t):
        c.setFillColor(COL[col]); c.setStrokeColor(INK); c.setLineWidth(0.6)
        c.rect(x + pad, y + pad + k * bw, bw, bw, fill=1, stroke=1)
    c.setLineWidth(3 if (sel or bad or good) else 1.6)
    c.setStrokeColor(SEL if sel else BAD if bad else OK if good else INK)
    p = c.beginPath(); p.moveTo(x, y + h); p.lineTo(x, y + 6 * s)
    p.arcTo(x, y, x + w, y + 12 * s, 180, 180); p.lineTo(x + w, y + h)
    c.drawPath(p, fill=0, stroke=1)
    text(c, x + w / 2, (y - (16 * s if sel else 0)) - 14 * s, label, 11 * s, "Helvetica-Bold", anchor="c")
    if bad:
        c.setStrokeColor(BAD); c.setLineWidth(3)
        cx, cy, r = x + w / 2, y + h + 14 * s, 8 * s
        c.line(cx - r, cy - r, cx + r, cy + r); c.line(cx - r, cy + r, cx + r, cy - r)
    return x + w / 2, y + h, w

def board(c, x, y, state, s=1.0, sel=None, bad=None, good=None, gap=26):
    tw = (30 + 8) * s
    pts = []
    for i, t in enumerate(state):
        pts.append(tube(c, x + i * (tw + gap * s), y, t, str(i + 1), s,
                        sel == i, bad == i, good == i))
    return pts

def board_width(n, s=1.0, gap=26): return n * (38 * s) + (n - 1) * gap * s

def arrow(c, x1, y1, x2, y2, color=INK, w=1.8, curve=0):
    c.setStrokeColor(color); c.setFillColor(color); c.setLineWidth(w)
    import math
    if curve:
        mx, my = (x1 + x2) / 2, max(y1, y2) + curve
        p = c.beginPath(); p.moveTo(x1, y1); p.curveTo(x1, my, x2, my, x2, y2)
        c.drawPath(p, fill=0, stroke=1); ang = math.atan2(y2 - my, x2 - x2 + 1e-9) if False else -math.pi / 2
    else:
        c.line(x1, y1, x2, y2); ang = math.atan2(y2 - y1, x2 - x1)
    L = 9; p = c.beginPath(); p.moveTo(x2, y2)
    p.lineTo(x2 - L * math.cos(ang - 0.4), y2 - L * math.sin(ang - 0.4))
    p.lineTo(x2 - L * math.cos(ang + 0.4), y2 - L * math.sin(ang + 0.4)); p.close()
    c.drawPath(p, fill=1, stroke=0)

# Window (SFML game window mockup)
WX, WY, WW, WH = 36, 70, 500, 430
def window(c, moves=0, status="Click a tube to pick it up.", status_color=INK, active_btn=None,
           level="Level 1", x=WX, y=WY, w=WW, h=WH, hud=True):
    c.setFillColor(WIN_BG); c.setStrokeColor(INK); c.setLineWidth(1.6)
    c.rect(x, y, w, h, fill=1, stroke=1)
    c.setFillColor(LIGHT); c.rect(x, y + h - 24, w, 24, fill=1, stroke=1)
    text(c, x + 10, y + h - 16, "Pour Logic", 10, "Helvetica-Bold")
    for k, col in enumerate(["#E04B4B", "#F2B705", "#3FAE5A"]):
        c.setFillColor(HexColor(col)); c.circle(x + w - 16 - k * 16, y + h - 12, 4.5, fill=1, stroke=0)
    if hud:
        text(c, x + 14, y + h - 50, level, 13, "Helvetica-Bold")
        text(c, x + 100, y + h - 50, f"Moves: {moves}", 13)
        bx = x + w - 14
        for lab in ["Menu", "Solve", "Restart"]:
            bw = 58 if lab != "Restart" else 66; bx -= bw
            button(c, bx, y + h - 60, bw, 24, lab, active=(lab == active_btn)); bx -= 8
        c.setStrokeColor(GREY); c.setLineWidth(0.8); c.line(x, y + h - 70, x + w, y + h - 70)
        c.setFillColor(white); c.setStrokeColor(GREY); c.rect(x + 10, y + 10, w - 20, 26, fill=1, stroke=1)
        text(c, x + 18, y + 19, status, 10.5, "Helvetica-Oblique", status_color)

def btn_pos(lab, x=WX, y=WY, w=WW, h=WH):
    bx = x + w - 14
    for l in ["Menu", "Solve", "Restart"]:
        bw = 58 if l != "Restart" else 66; bx -= bw
        if l == lab: return bx + bw / 2, y + h - 48
        bx -= 8

def board_in_window(c, state, x=WX, w=WW, by=WY + 110, **kw):
    bwid = board_width(len(state))
    return board(c, x + (w - bwid) / 2, by, state, **kw)

def header(c, num, title):
    text(c, 36, PH - 40, f"FRAME {num}", 11, "Helvetica-Bold", GREY)
    text(c, 36, PH - 64, title, 20, "Helvetica-Bold")
    c.setStrokeColor(INK); c.setLineWidth(1); c.line(36, PH - 74, PW - 36, PH - 74)

def notes(c, req, what, nxt, x=560, y=None, w=196):
    y = y or WY + WH - 6
    c.setFillColor(HexColor("#FFF6D6")); c.setStrokeColor(HexColor("#E3C766"))
    c.roundRect(x - 8, WY, w + 16, WH, 6, fill=1, stroke=1)
    text(c, x, y - 8, "COVERS", 9, "Helvetica-Bold", GREY)
    y = para(c, x, y - 24, w, req, 10.5, "Helvetica-Bold") - 8
    text(c, x, y, "WHAT HAPPENS", 9, "Helvetica-Bold", GREY)
    y = para(c, x, y - 16, w, what, 10) - 8
    text(c, x, y, "NEXT", 9, "Helvetica-Bold", GREY)
    para(c, x, y - 16, w, nxt, 10)

def footer(c, n):
    text(c, PW - 36, 30, f"Pour Logic - PR1 Part 2 Storyboard  |  {n}", 8.5, color=GREY, anchor="r")

def callout(c, x, y, s, w=150, color=OK):
    lines = []
    for l in s.split("\n"): lines += simpleSplit(l, "Helvetica", 9.5, w - 12)
    h = len(lines) * 12 + 10
    c.setFillColor(white); c.setStrokeColor(color); c.setLineWidth(1.4)
    c.roundRect(x, y, w, h, 4, fill=1, stroke=1)
    for k, l in enumerate(lines): text(c, x + 6, y + h - 15 - k * 12, l, 9.5)
    return h

def state_str(s): return "  ".join(f"[{i+1}] {''.join(t) or '-'}" for i, t in enumerate(s))

# ---------------- pages ----------------
def build(path):
    c = canvas.Canvas(path, pagesize=(PW, PH))
    c.setTitle("Pour Logic - PR1 Part 2 GUI Storyboard"); c.setAuthor("Dan Benedict G. Yu")
    page = [0]
    def nextp():
        page[0] += 1; footer(c, page[0]); c.showPage()

    # Cover
    text(c, PW / 2, PH - 150, "Pour Logic", 40, "Helvetica-Bold", anchor="c")
    text(c, PW / 2, PH - 180, "PR1 Part 2: GUI Storyboard", 16, anchor="c")
    text(c, PW / 2, PH - 204, "CMSC 122 - Data Structures and Algorithms  |  Dan Benedict G. Yu", 11, color=GREY, anchor="c")
    board(c, PW / 2 - board_width(5, 0.9) / 2, PH - 400, START, 0.9)
    rows = [("1", "Main menu", "Entry point"),
            ("2", "Starting board", "b.2 i, iii"),
            ("3", "Selecting a tube", "b.2 iii"),
            ("4", "Valid pour", "b.2 ii, iii"),
            ("5", "Mid-game (saved state)", "b.2 ii"),
            ("6", "Invalid move: wrong color", "b.2 iv"),
            ("7", "Invalid move: full / empty", "b.2 iv"),
            ("8", "Request solution", "b.2 v"),
            ("9", "Solution from current board", "b.3"),
            ("10", "Solution playback", "b.3"),
            ("11", "Puzzle solved", "End state")]
    y = 170
    for k, (n, t, r) in enumerate(rows):
        col, row = k // 6, k % 6
        x = 120 + col * 290; yy = y - row * 17
        text(c, x, yy, f"Frame {n}", 10, "Helvetica-Bold"); text(c, x + 60, yy, t, 10)
        text(c, x + 250, yy, r, 10, color=GREY, anchor="r")
    text(c, PW / 2, 48, "Legend:   R = red   G = green   B = blue   |   yellow outline = selected   red outline/X = invalid   green outline = completed",
         9, color=GREY, anchor="c")
    nextp()

    # Frame 1 - menu
    header(c, 1, "Main Menu")
    window(c, hud=False)
    text(c, WX + WW / 2, WY + WH - 110, "POUR LOGIC", 30, "Helvetica-Bold", anchor="c")
    text(c, WX + WW / 2, WY + WH - 132, "sort the colors", 11, "Helvetica-Oblique", GREY, anchor="c")
    for k, lab in enumerate(["Play", "Select Level", "How to Play", "Quit"]):
        button(c, WX + WW / 2 - 80, WY + 230 - k * 46, 160, 34, lab, active=(k == 0), size=12)
    cursor(c, WX + WW / 2 + 30, WY + 250)
    notes(c, "Entry point of the program",
          "Program opens to the menu. The player clicks Play to load Level 1. "
          "Select Level lists the available puzzles; How to Play shows the pouring rules.",
          "Click Play -> Frame 2")
    nextp()

    # Frame 2 - starting board
    header(c, 2, "Starting Board")
    window(c, 0)
    board_in_window(c, START)
    callout(c, WX + 20, WY + 270, "5 tubes, capacity 4.\nEach tube = a custom stack.", 150)
    notes(c, "b.2 i  Puzzle structure\nb.2 iii  In-place solution building",
          "The whole puzzle is on screen: every tube and every color layer. The board is stored as a "
          "list of tube stacks; nothing is hidden, so the player builds the solution directly on the board.\n"
          "HUD shows level, move count, and Restart / Solve / Menu.",
          "Player clicks tube 1 -> Frame 3")
    nextp()

    # Frame 3 - select
    header(c, 3, "Selecting a Source Tube")
    window(c, 0, "Tube 1 selected (top: red). Click a target tube.")
    pts = board_in_window(c, START, sel=0)
    cursor(c, pts[0][0] + 4, pts[0][1] - 40)
    arrow(c, pts[0][0], pts[0][1] + 18, pts[3][0], pts[3][1] + 18, SEL, curve=50)
    notes(c, "b.2 iii  In-place solution building",
          "Clicking a tube lifts it (yellow outline). The status bar says what was picked. "
          "Clicking the same tube again cancels the selection.",
          "Player clicks tube 4 -> Frame 4")
    nextp()

    # Frame 4 - valid pour
    header(c, 4, "Valid Pour (1 -> 4)")
    window(c, 1, "Poured red from tube 1 into tube 4.", OK)
    board_in_window(c, states[1])
    callout(c, WX + WW - 190, WY + 270, "Board saved after every action:\ncurrentBoard = new state\nmoves = 1", 170)
    notes(c, "b.2 ii  Puzzle information\nb.2 iii  In-place solution building",
          "The top red layer moves from tube 1 to empty tube 4. Move counter goes to 1. "
          "The program overwrites its saved 'latest configuration' with this new board.",
          "Player keeps playing (2 -> 5, 3 -> 1, 2 -> 4) -> Frame 5")
    nextp()

    # Frame 5 - mid game
    header(c, 5, "Mid-Game (Latest Configuration Saved)")
    window(c, 4, "Poured red from tube 2 into tube 4.", OK)
    board_in_window(c, MID)
    h = callout(c, WX + 20, WY + 262, "Saved latest configuration\n(bottom -> top):\n" +
                "\n".join(f"Tube {i+1}: {' '.join(t) or '(empty)'}" for i, t in enumerate(MID)), 170)
    notes(c, "b.2 ii  Puzzle information",
          "After 4 moves (1->4, 2->5, 3->1, 2->4) this is the latest board. "
          "This saved state is what the solver will start from later, not the original puzzle.",
          "Player tries an invalid move -> Frame 6")
    nextp()

    # Frame 6 - invalid color
    header(c, 6, "Invalid Move: Wrong Color")
    window(c, 4, "Invalid move: can't pour blue onto red.", BAD)
    pts = board_in_window(c, MID, sel=0, bad=3)
    arrow(c, pts[0][0], pts[0][1] + 18, pts[3][0] - 6, pts[3][1] + 32, BAD, curve=40)
    callout(c, WX + WW - 175, WY + 285, "Move rejected.\nBoard and move count\nstay the same.", 150, BAD)
    notes(c, "b.2 iv  Invalid configuration attempts",
          "Player picks tube 1 (top: blue) and clicks tube 4 (top: red). "
          "The rule check fails, the target flashes red, a warning appears, and the board is NOT changed.",
          "Other invalid cases -> Frame 7")
    nextp()

    # Frame 7 - full / empty (two mini windows)
    header(c, 7, "Invalid Moves: Full Tube / Empty Source")
    s = 0.62
    for k, (st, sel, bad, msg, cap) in enumerate([
            (MID, 2, 0, "Invalid: tube 1 is full.", "Tube 3 -> tube 1 (tube 1 already has 4 layers)"),
            (states[1], None, 4, "Invalid: tube 5 is empty.", "Clicking empty tube 5 as the source")]):
        x = WX + k * 255; w = 240
        c.setFillColor(WIN_BG); c.setStrokeColor(INK); c.setLineWidth(1.4); c.rect(x, WY + 60, w, 330, fill=1, stroke=1)
        c.setFillColor(LIGHT); c.rect(x, WY + 366, w, 24, fill=1, stroke=1)
        text(c, x + 8, WY + 374, "Pour Logic", 9, "Helvetica-Bold")
        pts = board(c, x + (w - board_width(5, s, 14)) / 2, WY + 160, st, s, sel=sel, bad=bad, gap=14)
        if sel is not None:
            arrow(c, pts[sel][0], pts[sel][1] + 10, pts[bad][0] + 6, pts[bad][1] + 26, BAD, curve=30)
        c.setFillColor(white); c.setStrokeColor(GREY); c.rect(x + 8, WY + 70, w - 16, 22, fill=1, stroke=1)
        text(c, x + 14, WY + 77, msg, 9.5, "Helvetica-Oblique", BAD)
        para(c, x, WY + 40, w, cap, 9.5, color=GREY)
    notes(c, "b.2 iv  Invalid configuration attempts",
          "Rules enforced:\n- target tube is full\n- source tube is empty\n- top colors don't match (Frame 6)\n"
          "Every invalid attempt shows a warning and leaves the board unchanged.",
          "Player clicks Solve -> Frame 8")
    nextp()

    # Frame 8 - solve request
    header(c, 8, "Requesting a Solution")
    window(c, 4, "Solving from current board...", INK, active_btn="Solve")
    board_in_window(c, MID)
    bx, by = btn_pos("Solve"); cursor(c, bx + 6, by - 2)
    callout(c, WX + 20, WY + 262, "Solver input = saved board\nfrom Frame 5, not the\noriginal puzzle.", 160, SEL)
    notes(c, "b.2 v  Request puzzle solution",
          "Player clicks Solve. The current saved board is handed to the solver "
          "(BFS with a queue + hash map of visited boards).",
          "Solver finishes -> Frame 9")
    nextp()

    # Frame 9 - solution list
    header(c, 9, "Solution From the Current Board")
    window(c, 4, f"Solution found: {len(SOL)} moves. Press Step or Auto-play.", OK, active_btn="Solve")
    pts = board(c, WX + 20, WY + 110, MID, 0.85, gap=16)
    m0 = SOL[0]; arrow(c, pts[m0[0]][0], pts[m0[0]][1] + 10, pts[m0[1]][0], pts[m0[1]][1] + 10, OK, curve=40)
    px, py, pw, ph = WX + WW - 170, WY + 50, 156, 300
    c.setFillColor(white); c.setStrokeColor(INK); c.setLineWidth(1.2); c.rect(px, py, pw, ph, fill=1, stroke=1)
    text(c, px + 10, py + ph - 20, "Solution", 12, "Helvetica-Bold")
    for k, m in enumerate(SOL):
        yy = py + ph - 44 - k * 20
        if k == 0:
            c.setFillColor(HexColor("#DFF3EF")); c.rect(px + 4, yy - 5, pw - 8, 18, fill=1, stroke=0)
        text(c, px + 12, yy, f"{k+1}.  Tube {mv(m)}", 11, "Helvetica-Bold" if k == 0 else "Helvetica")
    button(c, px + 10, py + 12, 64, 24, "Step"); button(c, px + 82, py + 12, 64, 24, "Auto-play")
    notes(c, "b.3  Problem resolution",
          f"The program shows the shortest move list ({len(SOL)} pours) starting from the player's "
          "current board. The next move is highlighted on the list and drawn as an arrow on the board.",
          "Player presses Step / Auto-play -> Frame 10")
    nextp()

    # Frame 10 - playback
    header(c, 10, "Solution Playback")
    s = 0.5; cols = 4
    show = list(range(1, len(sol_states)))
    for k, idx in enumerate(show[:8]):
        x = WX + (k % cols) * 125; y = WY + 230 - (k // cols) * 200
        c.setFillColor(WIN_BG); c.setStrokeColor(INK); c.setLineWidth(1); c.rect(x, y, 120, 180, fill=1, stroke=1)
        text(c, x + 8, y + 164, f"Step {idx}: {mv(SOL[idx-1])}", 10, "Helvetica-Bold")
        st = sol_states[idx]
        full = [i for i, t in enumerate(st) if len(t) == CAP and len(set(t)) == 1]
        bx = x + (120 - board_width(5, s, 8)) / 2
        for i, t in enumerate(st):
            tube(c, bx + i * (38 * s + 8 * s), y + 30, t, str(i + 1), s, good=(i in full))
        if k < len(show[:8]) - 1 and k % cols != cols - 1:
            arrow(c, x + 120, y + 90, x + 125, y + 90, GREY, 1.2)
    notes(c, "b.3  Problem resolution",
          "Each Step applies the next pour on the real board so the player can watch the solution "
          "play out. Tubes turn green when they are complete. Move counter keeps counting.",
          "Last step -> Frame 11")
    nextp()

    # Frame 11 - solved
    header(c, 11, "Puzzle Solved")
    window(c, 4 + len(SOL), "All tubes sorted!", OK)
    final = sol_states[-1]
    full = [i for i, t in enumerate(final) if t]
    bwid = board_width(5); bx0 = WX + (WW - bwid) / 2
    for i, t in enumerate(final): tube(c, bx0 + i * 64, WY + 70, t, str(i + 1), good=(i in full))
    c.setFillColor(white); c.setStrokeColor(OK); c.setLineWidth(2)
    c.roundRect(WX + 110, WY + 270, 280, 80, 8, fill=1, stroke=1)
    text(c, WX + 250, WY + 325, "PUZZLE SOLVED!", 18, "Helvetica-Bold", OK, anchor="c")
    text(c, WX + 250, WY + 302, f"Your moves: {4 + len(SOL)}    Optimal: {len(OPT_START)}", 12, anchor="c")
    button(c, WX + 160, WY + 276, 80, 20, "Next Level", size=9); button(c, WX + 260, WY + 276, 80, 20, "Menu", size=9)
    notes(c, "End state",
          "When every tube holds one color (or is empty) the win popup appears. "
          "It compares the player's move count to the optimal count from BFS on the original puzzle.",
          "Next Level -> Frame 2 (new puzzle)\nMenu -> Frame 1")
    nextp()

    # Flow overview
    text(c, 36, PH - 64, "Storyboard Flow", 20, "Helvetica-Bold")
    c.setStrokeColor(INK); c.setLineWidth(1); c.line(36, PH - 74, PW - 36, PH - 74)
    boxes = {1: (50, 420, "1 Menu"), 2: (230, 420, "2 Start board"), 3: (410, 420, "3 Select tube"),
             4: (590, 420, "4 Valid pour"), 5: (590, 300, "5 Mid-game"), 6: (410, 300, "6 Wrong color"),
             7: (410, 200, "7 Full / empty"), 8: (230, 300, "8 Solve"), 9: (230, 180, "9 Solution list"),
             10: (410, 90, "10 Playback"), 11: (590, 90, "11 Solved")}
    bw, bh = 120, 40
    for n, (x, y, lab) in boxes.items():
        c.setFillColor(HexColor("#FFF6D6") if n in (6, 7) else white); c.setStrokeColor(INK); c.setLineWidth(1.3)
        c.roundRect(x, y, bw, bh, 6, fill=1, stroke=1); text(c, x + bw / 2, y + 15, lab, 11, "Helvetica-Bold", anchor="c")
    def link(a, b, lab="", side=("r", "l")):
        ax, ay = boxes[a][:2]; bx, by = boxes[b][:2]
        pos = {"r": (bw, bh / 2), "l": (0, bh / 2), "t": (bw / 2, bh), "b": (bw / 2, 0)}
        x1, y1 = ax + pos[side[0]][0], ay + pos[side[0]][1]; x2, y2 = bx + pos[side[1]][0], by + pos[side[1]][1]
        arrow(c, x1, y1, x2, y2, INK, 1.4)
        if lab:
            if abs(y1 - y2) < 1: text(c, (x1 + x2) / 2, y1 + 6, lab, 8.5, color=GREY, anchor="c")
            else: text(c, (x1 + x2) / 2 + 6, (y1 + y2) / 2, lab, 8.5, color=GREY)
    link(1, 2, "Play"); link(2, 3, "click"); link(3, 4, "click target")
    link(4, 5, "more moves", ("b", "t")); link(5, 6, "bad pour", ("l", "r")); link(6, 7, "", ("b", "t"))
    link(6, 8, "Solve", ("l", "r")); link(8, 9, "", ("b", "t")); link(9, 10, "Step", ("b", "l"))
    link(10, 11, "done");
    para(c, 60, 60, 640, "Invalid moves (yellow) always return the player to the same board. "
         "Restart reloads Frame 2; Menu returns to Frame 1 from any screen.", 9.5, color=GREY)
    nextp()
    c.save()

if __name__ == "__main__":
    print("MID:", MID, "\nSOL:", [mv(m) for m in SOL], "\nOPT from start:", len(OPT_START))
    build(sys.argv[1] if len(sys.argv) > 1 else "PourLogic_Storyboard.pdf")
