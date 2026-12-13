#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
mode="${1:-}"
if [ "$#" -gt 1 ] || { [ -n "$mode" ] && [ "$mode" != "--preview" ]; }; then
  echo "Usage: ./render.sh [--preview]" >&2; exit 2
fi
if [ "$(uname -s)" != "Darwin" ]; then echo 'The reference renderer requires macOS.' >&2; exit 2; fi
encoder="${FFMPEG:-ffmpeg}"
command -v "$encoder" >/dev/null || { echo 'Install FFmpeg with libx264, or set FFMPEG to its executable path.' >&2; exit 2; }
command -v clang++ >/dev/null || { echo 'Install the Xcode Command Line Tools.' >&2; exit 2; }
mkdir -p build renders
clang++ -O3 -ffast-math -fobjc-arc -std=c++17 -fblocks -Wno-deprecated-declarations \
  -framework Foundation -framework AVFoundation -framework CoreMedia -framework CoreVideo \
  -framework CoreGraphics -framework ImageIO -framework CoreText renderer/film.mm -o build/film
name=snowwalk-simulated
bitrate=8500k
if [ "$mode" = "--preview" ]; then name="$name-preview"; bitrate=2300k; fi
dest="renders/$name.mp4"
temp="renders/.$name.$$.mp4"
trap 'rm -f -- "$temp"' EXIT
build/film --jpeg-pipe "$mode" | "$encoder" -hide_banner -loglevel error -xerror -y \
  -f image2pipe -framerate 30 -c:v mjpeg -i pipe:0 -an -c:v libx264 -preset fast -b:v "$bitrate" -bf 0 \
  -vf 'scale=in_range=full:out_range=limited:in_color_matrix=bt709:out_color_matrix=bt709' \
  -pix_fmt yuv420p -colorspace bt709 -color_primaries bt709 -color_trc bt709 -movflags +faststart "$temp"
"$encoder" -hide_banner -v error -xerror -c:v h264 -i "$temp" -map 0:v:0 -c:v rawvideo -f null -
mv -- "$temp" "$dest"
printf 'Rendered and decoded: %s\n' "$dest"
