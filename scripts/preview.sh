#!/bin/sh
set -eu

scripts_dir=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
layout_dir=$(CDPATH= cd -- "$scripts_dir/../../../../FuHual" && pwd)
preview="$scripts_dir/FuHual Preview.svg"

python3 "$scripts_dir/render_layout.py" \
    "$layout_dir/FuHual LEFT/FuHual LEFT.json" \
    "$layout_dir/FuHual RIGHT/FuHual RIGHT.json" \
    --output "$preview"
exec xdg-open "$preview"
