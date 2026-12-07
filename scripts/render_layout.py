#!/usr/bin/env python3
"""Render normalized KLE-ng JSON to an offline SVG or PNG preview."""

import argparse
import html
import json
import math
import re
import shutil
import subprocess
import xml.etree.ElementTree as ET
from pathlib import Path

UNIT = 54
PADDING = 12


def rectangle_path(rectangles, radius):
    """Find and round the perimeter of up to two overlapping rectangles."""
    xs = sorted({x for x, _, right, _ in rectangles for x in (x, right)})
    ys = sorted({y for _, y, _, bottom in rectangles for y in (y, bottom)})
    edges = set()
    for left, right in zip(xs, xs[1:]):
        for top, bottom in zip(ys, ys[1:]):
            if not any(x <= left < right <= r and y <= top < bottom <= b
                       for x, y, r, b in rectangles):
                continue
            corners = [(left, top), (right, top), (right, bottom), (left, bottom)]
            for a, b in zip(corners, corners[1:] + corners[:1]):
                if (b, a) in edges:
                    edges.remove((b, a))
                else:
                    edges.add((a, b))
    paths = []
    while edges:
        start, end = min(edges)
        edges.remove((start, end))
        points = [start]
        while end != start:
            points.append(end)
            edge = min(e for e in edges if e[0] == end)
            edges.remove(edge)
            end = edge[1]
        corners = []
        for a, b, c in zip(points[-1:] + points[:-1], points, points[1:] + points[:1]):
            if a[0] == b[0] == c[0] or a[1] == b[1] == c[1]:
                continue
            def towards(p):
                dx, dy = p[0] - b[0], p[1] - b[1]
                scale = min(0.5, radius / math.hypot(dx, dy))
                return f'{b[0] + scale * dx:g} {b[1] + scale * dy:g}'
            corners.append((towards(a), f'{b[0]:g} {b[1]:g}', towards(c)))
        paths.append(f'M {corners[0][0]}' + ''.join(
            f' L {a} Q {b} {c}' for a, b, c in corners) + ' Z')
    return ''.join(paths)


def key_rectangles(key):
    x, y = key.get('x', 0), key.get('y', 0)
    w, h = key.get('width', 1), key.get('height', 1)
    second_x, second_y = x + key.get('x2', 0), y + key.get('y2', 0)
    secondary = (second_x, second_y, second_x + key.get('width2', w), second_y + key.get('height2', h))
    return [tuple(v * UNIT for v in r) for r in [(x, y, x + w, y + h), secondary]]


def color_variant(color, factor):
    if len(color) == 7 and color.startswith('#'):
        return '#' + ''.join(f'{round(min(255, int(color[i:i+2], 16) * factor)):02x}' for i in (1, 3, 5))
    return color


def label_text(label):
    # Decode KLE's entities without interpreting the resulting literal < or & as markup.
    lines = re.sub(r'<[^>]+>', lambda m: '\n' if m[0].lower().startswith('<br') else '', label)
    return [html.unescape(line) for line in lines.splitlines()]


def draw_key(group, key, rectangles):
    x, y, right, bottom = rectangles[0]
    color = key.get('color', '#cccccc')
    if not key.get('decal', False):
        ET.SubElement(group, 'path', d=rectangle_path(rectangles, 5), fill=color, stroke='#333333')
        inner = [(l + 6, t + 3, r - 6, b - 9) for l, t, r, b in rectangles]
        ET.SubElement(group, 'path', d=rectangle_path(inner, 3), fill=color_variant(color, 1.2))
    left, top, inner_right, inner_bottom = x + 9, y + 6, right - 9, bottom - 12
    if key.get('nub', False):
        ET.SubElement(group, 'rect', x=f'{(x + right) / 2 - 5:g}', y=f'{inner_bottom - 5:g}',
                      width='10', height='2', rx='1', fill=color_variant(color, 0.8))
    default = key.get('default', {})
    sizes, colors = key.get('textSize', []), key.get('textColor', [])
    labels = key.get('labels', [])[:12]
    for i, label in enumerate(labels):
        if not label:
            continue
        lines = label_text(label)
        size = (sizes[i] if i < len(sizes) else 0) or default.get('textSize', 3)
        size = 6 + 2 * size
        if i >= 9:
            size = min(10, size * 0.8)
        column, row = i % 3, i // 3
        fill = (colors[i] if i < len(colors) else '') or default.get('textColor', '#000000')
        # Match KLE-ng's nine top anchors and three smaller front-face anchors.
        xx = [left, (left + inner_right) / 2, inner_right][column]
        step = size * 1.2
        yy = [top + size * 0.8, (top + inner_bottom) / 2 + size * 0.35 - (len(lines) - 1) * step / 2,
              inner_bottom - (len(lines) - 1) * step, bottom - 2][row]
        # Keep narrow caps readable: PCB coordinates can sit just below the
        # Fn caption, in the same lower-right corner, instead of sharing a line.
        if i == 8 and re.fullmatch(r'\d+,\d+', label) and any(labels[6:8]):
            yy = bottom - 2
        for j, line in enumerate(lines):
            attrs = {'x': f'{xx:g}', 'y': f'{yy + j * step:g}', 'fill': fill,
                     'font-size': f'{size:g}', 'text-anchor': ('start', 'middle', 'end')[column]}
            ET.SubElement(group, 'text', attrs).text = line


def render(layout, keys):
    visible = [key for key in keys if not key.get('ghost', False)]
    if not visible:
        raise ValueError('no visible keys')
    svg = ET.Element('svg', xmlns='http://www.w3.org/2000/svg')
    board = ET.SubElement(svg, 'g', {'font-family': 'DejaVu Sans, sans-serif'})
    corners = []
    for key in visible:
        rectangles = key_rectangles(key)
        angle = key.get('rotation_angle', 0)
        ox = key.get('rotation_x', 0) * UNIT
        oy = key.get('rotation_y', 0) * UNIT
        group = ET.SubElement(board, 'g')
        if angle:
            group.set('transform', f'rotate({angle:g} {ox:g} {oy:g})')
        cos, sin = math.cos(math.radians(angle)), math.sin(math.radians(angle))
        for x, y, right, bottom in rectangles:
            for px, py in ((x, y), (right, y), (right, bottom), (x, bottom)):
                dx, dy = px - ox, py - oy
                corners.append((ox + dx * cos - dy * sin, oy + dx * sin + dy * cos))
        draw_key(group, key, rectangles)
    xs, ys = zip(*corners)
    x, y = math.floor(min(xs)) - PADDING, math.floor(min(ys)) - PADDING
    width, height = math.ceil(max(xs)) + PADDING - x, math.ceil(max(ys)) + PADDING - y
    svg.attrib.update({'width': str(width), 'height': str(height), 'viewBox': f'{x} {y} {width} {height}'})
    if background := layout.get('meta', {}).get('backcolor'):
        svg.insert(0, ET.Element('rect', x=str(x), y=str(y), width=str(width), height=str(height), fill=background))
    ET.indent(svg)
    return ET.tostring(svg, encoding='utf-8', xml_declaration=True)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('layouts', type=Path, nargs='+', help='normalized KLE-ng JSON file(s), rendered together')
    parser.add_argument('-o', '--output', type=Path, help='output .svg or .png (default: first input with .svg)')
    args = parser.parse_args()
    output = args.output or args.layouts[0].with_suffix('.svg')
    if output.suffix.lower() not in ('.svg', '.png'):
        parser.error('output must end in .svg or .png')
    try:
        layouts = [json.loads(path.read_text(encoding='utf-8')) for path in args.layouts]
        for path, layout in zip(args.layouts, layouts):
            if not isinstance(layout, dict) or not isinstance(layout.get('keys'), list):
                raise ValueError(f'{path}: expected normalized KLE-ng JSON with a keys array')
        svg = render(layouts[0], [key for layout in layouts for key in layout['keys']])
        if output.suffix.lower() == '.png':
            converter = shutil.which('rsvg-convert')
            if not converter:
                raise ValueError('PNG output requires rsvg-convert (librsvg); SVG needs only Python')
            svg = subprocess.run([converter], input=svg, capture_output=True, check=True).stdout
        output.write_bytes(svg)
    except (OSError, ValueError, subprocess.CalledProcessError) as exc:
        parser.error(str(exc))
    print(output.resolve())


if __name__ == '__main__':
    main()
