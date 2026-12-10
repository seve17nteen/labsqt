#!/usr/bin/env sh
set -eu

if [ "$#" -ne 1 ]; then
    echo "Usage: sh scripts/deploy-linux.sh path/to/DeployDemo" >&2
    exit 2
fi

root=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
executable=$(realpath -- "$1")
command -v linuxdeploy >/dev/null
command -v linuxdeploy-plugin-qt >/dev/null
mkdir -p "$root/dist"
export APPIMAGE_EXTRACT_AND_RUN=1
cd "$root/dist"
linuxdeploy --appdir AppDir --executable "$executable" --desktop-file "$root/scripts/deploydemo.desktop" \
    --icon-file "$root/icons/app.svg" --plugin qt --output appimage
