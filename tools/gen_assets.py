#!/usr/bin/env python3
"""Generate clean MOD catalog screenshot and thumbnail PNGs with zero external dependencies."""
import os
import struct
import zlib


def write_png(path, w, h, rgb_buf):
    def chunk(tag, data):
        return (
            struct.pack("!I", len(data))
            + tag
            + data
            + struct.pack("!I", zlib.crc32(tag + data) & 0xFFFFFFFF)
        )

    raw = bytearray()
    stride = w * 3
    for y in range(h):
        raw.append(0)
        raw.extend(rgb_buf[y * stride : (y + 1) * stride])

    ihdr = struct.pack("!IIBBBBB", w, h, 8, 2, 0, 0, 0)
    png = (
        b"\x89PNG\r\n\x1a\n"
        + chunk(b"IHDR", ihdr)
        + chunk(b"IDAT", zlib.compress(bytes(raw), 9))
        + chunk(b"IEND", b"")
    )
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        f.write(png)


def render_pedal_image(w, h):
    buf = bytearray(w * h * 3)

    def set_px(x, y, r, g, b):
        if 0 <= x < w and 0 <= y < h:
            idx = (y * w + x) * 3
            buf[idx] = r
            buf[idx + 1] = g
            buf[idx + 2] = b

    def fill_rect(x0, y0, x1, y1, r, g, b):
        for y in range(max(0, int(y0)), min(h, int(y1))):
            row = y * w * 3
            for x in range(max(0, int(x0)), min(w, int(x1))):
                idx = row + x * 3
                buf[idx] = r
                buf[idx + 1] = g
                buf[idx + 2] = b

    def fill_circle(cx, cy, rad, r, g, b):
        r2 = rad * rad
        for y in range(max(0, int(cy - rad)), min(h, int(cy + rad) + 1)):
            dy = y - cy
            for x in range(max(0, int(cx - rad)), min(w, int(cx + rad) + 1)):
                dx = x - cx
                if dx * dx + dy * dy <= r2:
                    set_px(x, y, r, g, b)

    # Dark anodized pedal chassis
    fill_rect(0, 0, w, h, 26, 30, 38)
    # Bezel border
    bw = max(2, w // 200)
    fill_rect(0, 0, w, bw, 58, 66, 80)
    fill_rect(0, h - bw, w, h, 58, 66, 80)
    fill_rect(0, 0, bw, h, 58, 66, 80)
    fill_rect(w - bw, 0, w, h, 58, 66, 80)

    # Top header strip
    hdr_h = int(h * 0.22)
    fill_rect(bw, bw, w - bw, hdr_h, 34, 39, 49)

    # Amber brand bar
    fill_rect(int(w * 0.03), int(h * 0.06), int(w * 0.16), int(h * 0.09), 245, 158, 11)
    fill_rect(int(w * 0.03), int(h * 0.12), int(w * 0.20), int(h * 0.16), 226, 232, 240)

    # 5 rotary knobs across header
    knob_r = max(4, int(h * 0.055))
    for i in range(5):
        kx = int(w * (0.44 + i * 0.09))
        ky = int(hdr_h * 0.55)
        fill_circle(kx, ky, knob_r + 1, 90, 102, 122)
        fill_circle(kx, ky, knob_r - 1, 32, 37, 47)
        fill_rect(kx - 1, ky - knob_r + 1, kx + 2, ky, 245, 158, 11)

    # Red status LED + footswitch
    fill_circle(int(w * 0.93), int(hdr_h * 0.35), max(2, int(h * 0.018)), 239, 68, 68)
    fill_circle(int(w * 0.93), int(hdr_h * 0.72), max(4, int(h * 0.038)), 180, 192, 208)

    # Cream solderless breadboard slab
    bx0, by0 = int(w * 0.06), int(h * 0.30)
    bx1, by1 = int(w * 0.94), int(h * 0.88)
    fill_rect(bx0, by0, bx1, by1, 242, 239, 231)

    # Top/bottom red (+9V) and blue (GND) rails
    rail_h = max(1, h // 120)
    fill_rect(bx0 + 6, by0 + int((by1 - by0) * 0.05), bx1 - 6, by0 + int((by1 - by0) * 0.05) + rail_h, 220, 38, 38)
    fill_rect(bx0 + 6, by0 + int((by1 - by0) * 0.14), bx1 - 6, by0 + int((by1 - by0) * 0.14) + rail_h, 37, 99, 235)
    fill_rect(bx0 + 6, by1 - int((by1 - by0) * 0.14), bx1 - 6, by1 - int((by1 - by0) * 0.14) + rail_h, 37, 99, 235)
    fill_rect(bx0 + 6, by1 - int((by1 - by0) * 0.05), bx1 - 6, by1 - int((by1 - by0) * 0.05) + rail_h, 220, 38, 38)

    # Center DIP ravine
    mid_y = (by0 + by1) // 2
    fill_rect(bx0 + 4, mid_y - max(2, h // 80), bx1 - 4, mid_y + max(2, h // 80), 210, 206, 195)

    # Tie-point holes grid (30 cols x 10 rows)
    cols = 30
    hole_sz = max(1, w // 220)
    for c in range(cols):
        hx = bx0 + int((bx1 - bx0) * (0.04 + 0.92 * c / (cols - 1)))
        for row_frac in (0.24, 0.30, 0.36, 0.42, 0.58, 0.64, 0.70, 0.76):
            hy = by0 + int((by1 - by0) * row_frac)
            fill_rect(hx - hole_sz, hy - hole_sz, hx + hole_sz, hy + hole_sz, 59, 66, 82)

    # Illustrative Fuzz components on breadboard
    # On-board IN jack (col 1) and OUT jack (col 30) modules with orange/green wires
    in_jx = bx0 + int((bx1 - bx0) * 0.04)
    out_jx = bx0 + int((bx1 - bx0) * 0.96)
    jy = by0 + int((by1 - by0) * 0.19)
    jw = max(4, int(w * 0.018))
    jh = max(3, int(h * 0.028))
    fill_rect(in_jx - jw, jy - jh, in_jx + jw, jy + jh, 30, 41, 59)
    fill_rect(in_jx - jw, jy - jh, in_jx + jw, jy - jh + 1, 249, 115, 22)
    fill_circle(in_jx - jw // 3, jy, max(2, jh // 2), 148, 163, 184)
    fill_rect(in_jx, jy + jh, bx0 + int((bx1 - bx0) * 0.12), jy + jh + max(2, h // 90), 249, 115, 22)
    fill_rect(out_jx - jw, jy - jh, out_jx + jw, jy + jh, 30, 41, 59)
    fill_rect(out_jx - jw, jy - jh, out_jx + jw, jy - jh + 1, 34, 197, 94)
    fill_circle(out_jx - jw // 3, jy, max(2, jh // 2), 148, 163, 184)
    fill_rect(bx1 - int((bx1 - bx0) * 0.14), jy + jh, out_jx, jy + jh + max(2, h // 90), 34, 197, 94)
    # Resistors (tan body with bands)
    for rx in (0.24, 0.44, 0.64):
        x = bx0 + int((bx1 - bx0) * rx)
        y = by0 + int((by1 - by0) * 0.30)
        fill_rect(x - int(w * 0.025), y - max(2, h // 55), x + int(w * 0.025), y + max(2, h // 55), 230, 200, 150)
        fill_rect(x - int(w * 0.012), y - max(2, h // 55), x - int(w * 0.008), y + max(2, h // 55), 220, 38, 38)
        fill_rect(x, y - max(2, h // 55), x + int(w * 0.004), y + max(2, h // 55), 249, 115, 22)
    # 2 Black TO-92 Transistors (Fuzz Face Q1, Q2)
    for qx in (0.33, 0.53):
        x = bx0 + int((bx1 - bx0) * qx)
        y = by0 + int((by1 - by0) * 0.43)
        fill_circle(x, y, max(4, int(h * 0.036)), 30, 41, 59)
    # Electrolytic blue capacitors
    for cx in (0.18, 0.48):
        x = bx0 + int((bx1 - bx0) * cx)
        y = by0 + int((by1 - by0) * 0.67)
        fill_circle(x, y, max(4, int(h * 0.035)), 29, 78, 216)
    # Ceramic orange capacitor
    fill_circle(bx0 + int((bx1 - bx0) * 0.72), by0 + int((by1 - by0) * 0.35), max(3, int(h * 0.028)), 217, 119, 6)
    # Blue trimpots
    for px in (0.50, 0.80):
        x = bx0 + int((bx1 - bx0) * px)
        y = by0 + int((by1 - by0) * 0.68)
        s = max(4, int(h * 0.04))
        fill_rect(x - s, y - s, x + s, y + s, 3, 105, 161)
        fill_circle(x, y, max(2, s // 2), 226, 232, 240)

    # Bottom status green pill
    fill_rect(int(w * 0.80), int(h * 0.91), int(w * 0.94), int(h * 0.96), 34, 197, 94)

    return buf


if __name__ == "__main__":
    base = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "modgui")
    write_png(os.path.join(base, "screenshot-breadboard.png"), 640, 320, render_pedal_image(640, 320))
    write_png(os.path.join(base, "thumbnail-breadboard.png"), 256, 128, render_pedal_image(256, 128))
    print("Generated modgui/screenshot-breadboard.png and modgui/thumbnail-breadboard.png")
