#!/bin/bash
# Run from anywhere. Builds and inspects a local package without installing it.
set -euo pipefail
cd "$(dirname "$0")"
root=$PWD
die() { printf 'The Hive Launcher: %s\n' "$*" >&2; exit 1; }
[[ $(uname -s) == Haiku ]] || die 'Build this package on Haiku.'
for tool in make package getarch rc xres mimeset nm mktemp; do
    command -v "$tool" >/dev/null || die "Missing tool: $tool"
done
version=$(awk -F'"' '/^#define HIVE_VERSION / {print $2}' src/Version.h)
[[ $version =~ ^[0-9]+[.][0-9]+[.][0-9]+$ ]] || die 'Cannot determine source version.'
revision=${REVISION:-1}
[[ $revision =~ ^[1-9][0-9]*$ ]] || die 'REVISION must be a positive integer.'
arch=$(getarch)
case "$arch" in
    x86_64|x86|arm64|riscv64) ;;
    x86_gcc2) die 'Use a modern C++17 Haiku architecture. This script does not package gcc2 hybrid builds.' ;;
    *) die "Unverified Haiku architecture: $arch" ;;
esac
release="$version-$revision"
name=thehivelauncher
out="$root/dist"
filename="$name-$release-$arch.hpkg"
mkdir -p "$out"
work=$(mktemp -d "$out/.hive.XXXXXXXX")
trap 'rm -rf -- "$work"' EXIT
stage="$work/root"
mkdir -p "$stage/apps" "$stage/data/deskbar/menu/Applications" \
    "$stage/documentation/packages/$name" "$stage/data/licenses"
# Use a private build tree so the running launcher is never overwritten.
mkdir "$work/build"
cp -R src tools Makefile TheHiveLauncher.rdef "$work/build/"
make -C "$work/build" check
mv "$work/build/TheHiveLauncher" "$stage/apps/TheHiveLauncher"
cp TheHiveLauncher-Manual.pdf "$stage/documentation/packages/$name/"
ln -s ../../../../apps/TheHiveLauncher "$stage/data/deskbar/menu/Applications/The Hive Launcher"
[[ -x "$stage/data/deskbar/menu/Applications/The Hive Launcher" ]] || die 'Broken Deskbar link.'
cp LICENSE.txt "$stage/data/licenses/TheHiveLauncher"
cp LICENSE.txt COPYRIGHT.txt "$stage/documentation/packages/$name/"
cat > "$stage/.PackageInfo" <<META
name $name
version $release
architecture $arch
summary "A customisable honeycomb desktop launcher"
description "The Hive Launcher by Bee Happy Software opens applications, files and folders from configurable hexagons. Includes a desktop replicant and a PDF manual."
vendor "Bee Happy Software"
packager "Bee Happy Software"
copyrights {
    "Bee Happy Software"
}
licenses {
    "TheHiveLauncher"
}
provides {
    $name = $release
    app:thehivelauncher = $version
}
requires {
    haiku
    lib:libz
}
META
package create -C "$stage" "$work/$filename"
[[ -s "$work/$filename" ]] || die 'Package creation produced no data.'
package list "$work/$filename" > "$work/list"
for item in TheHiveLauncher-Manual.pdf 'The Hive Launcher' TheHiveLauncher; do
    grep -Fq "$item" "$work/list" || die "Missing package entry: $item"
done
mv -f "$work/$filename" "$out/$filename"
printf 'Created %s\n' "$out/$filename"
