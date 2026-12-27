# The Hive Launcher 0.1.17
Bee Happy Software · Native launcher and desktop replicant for Haiku

A free, community-driven, source-available honeycomb launcher for Haiku OS. Free to use, modify and share. Not for resale.

![The Hive Launcher on Haiku with raised hexagonal shortcuts and an empty plus tile](docs/screenshots/hive-launcher.webp)

Start with **TheHiveLauncher-Manual.pdf**. In the app, right-click a tile and open **Help > User manual**. The editable text is in [docs/Manual.md](docs/Manual.md).

## Build and run

Extract the folder to a permanent location. Use a Haiku desktop session with a C++17 toolchain compatible with Tracker, zlib development files and Haiku’s native build tools. Open Terminal in the extracted folder.

```sh
make
make check
./TheHiveLauncher
```

The first command builds the application and embeds both icon sizes. The optional second command checks for the exported replicant entry point. It does not launch Tracker. Use `make test` for portable tests.

## Build an HPKG

Run `make hpkg` or `bash make-hpkg.sh` on Haiku. On x86_64, look for `dist/thehivelauncher-0.1.17-1-x86_64.hpkg`. A new build replaces the same output filename. Use `REVISION=2 make hpkg` to change the revision. The script does not install the package.

## Upgrade safely

Back up the HexDock settings and custom images first. See manual page 5. Close the previous launcher and avoid keeping two registered executable versions. The HexDock application signature and desktop archive class remain unchanged. A running desktop copy may need a new login to load the updated code.

## Release notes

Hover to see an application, file or folder name above its full path. Press a shortcut to spin its icon once. Dragging stops the spin and shows the moving icon over a green target. Drop files, folders or applications from Tracker onto a tile to add shortcuts. Hovering magnifies the tile and adds a honey-gold outline. All three options are enabled by default. Right-click > Settings lets you turn each effect off independently. Hovering leaves the layout and click areas unchanged.

See [DEVELOPMENT.md](DEVELOPMENT.md) for source structure, test coverage, documentation updates and release checks. Native build and Tracker behaviour still require verification on Haiku.

## Licence

Copyright © 2026 Bee Happy Software. The Hive Launcher is free to use, study, modify and share without charge under the [Bee Happy Software Free Use Licence 1.0](LICENSE.txt). Resale and paid distribution require separate written permission. See [COPYRIGHT.txt](COPYRIGHT.txt) for attribution and branding requirements.
