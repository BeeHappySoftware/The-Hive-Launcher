# Maintenance notes
The Hive Launcher · Bee Happy Software

## Where to make changes

| File | Responsibility |
| --- | --- |
| src/TheHiveLauncher.cpp | Application, dock window, shared view, file panels, messages, rendering and archive conversion |
| src/Layout.h | Axial grid positions, tile removal, shortcut swaps and fallback colours |
| src/Geometry.h and src/Perspective.h | Tile dimensions, hit areas, face geometry and shading |
| src/Settings.h and src/TileStyle.h | Settings dialog, size limits and applying a selection to one tile or the whole hive |
| src/SettingsFile.h | Replacing saved layouts after a successful write |
| src/HelpWindows.h | About animation and scrollable manual |
| tools/SetIcon.cpp | Embedding and checking 16 and 32 px Tracker icons |
| src/Version.h | Application and package version |

The UI headers HelpWindows.h and Settings.h are included in the private namespace in TheHiveLauncher.cpp. Keep HexDockView global and exported. Haiku loads its Instantiate method by name. Makefile uses the C++17 compiler for the app and icon helper.

## Layout and persistence

A shortcut owns its target and icon path. A tile owns its position, colour, size and gradient. Swap only the two paths when dragging. Preserve at least one tile. A preset of -1 inherits the hive size. Explicit indices 0 through 4 represent 16, 24, 32, 48 and 64 px. The scope menu uses separate keep-existing choices. Check every neighbour on edits and when loading old layouts. Wheel changes clamp at the endpoints and can reduce size differences.

Keep application/x-vnd.HexDock in both the C++ code and TheHiveLauncher.rdef. The main layout uses HexDock_settings. Each replicant has an archived snapshot and a separate file ending in _replicant_<id>. The desktop position belongs to Tracker. Avoid writing the host window frame from a replicant.

Save flattens the message in memory and writes a temporary file next to the destination. Only a successful write, sync and close lead to replacement. A failed replacement reports to stderr. This protects against partial writes but supplies no version history. Keep backups before upgrades.

## Documentation and release

1. Change HIVE_VERSION in src/Version.h. Update the version examples in README.md.
2. Edit docs/Manual.md. Keep one page per top-level heading, a subtitle and four subsections per page. The five illustration positions follow the existing page order.
3. Run `python3 docs/build_manual.py` with ReportLab, Pillow with WebP support and DejaVu Sans installed. Set HIVE_FONTS to the directory containing DejaVuSans.ttf and DejaVuSans-Bold.ttf if needed. Check the PDF visually. Commit both TheHiveLauncher-Manual.pdf and src/Manual.h. Ordinary builds use the generated files directly.
4. Keep src/BeeFrames.h and tools/IconData.h with the original artwork in branding/. These headers hold compressed animation frames and indexed-icon input pixels. Replacing the artwork alone does not regenerate them.
5. Run `make test`. The fourteen portable programs cover hover titles, drag release decisions, spin timing and alignment, hover geometry and drawing order, animation decoding, colours, geometry, custom icons, last-tile protection, layout, perspective, compact frames, failed settings writes and all 15,625 combinations of six neighbours.
6. On Haiku run `make clean`, `make`, `make check` and `make hpkg`. The packaging script uses an isolated build directory. Its primary target is native x86_64. It excludes gcc2 hybrid builds. Inspect the metadata, dependencies and Deskbar link on the target machine. The package includes the root LICENSE.txt and COPYRIGHT.txt. Review both before distribution.

## Native acceptance checks

- Start with a backed-up 0.1.13 layout. Verify application and folder launches, colours, custom images and the final-tile guard.
- Put 16 and 64 px tiles on opposite sides of a gap. Fill it and confirm only 32 px is available. Apply a gradient to all tiles while preserving their sizes. Check all three render styles.
- Test both Tracker icon sizes, the manual scroll range and the About window. Confirm launch is silent and the bee appears only in About.
- Drag a copy to the desktop. Edit it, close the setup window and log back in. Check that the two layouts remain independent. Verify moving and removing the copy by its handle.
- Test the HPKG on a clean Haiku installation. Open the launcher from Deskbar and confirm the PDF is under documentation/packages/thehivelauncher.

## Hover checks

Only the painted tile grows. Hit testing uses the original shape, and the hovered tile draws last. Test leaving the view quickly, opening the context menu, hovering over an empty tile, swapping shortcuts and moving over the replicant handle. Check both switches independently after restarting. The short message timer belongs to the view and leaves Tracker's pulse rate unchanged.

Test Spin on press with a folder and a rectangular custom icon. Verify a quick click launches once, dragging cancels rotation, and empty tiles and secondary clicks stay still. Disable the effect and verify the choice after reopening both the window and desktop copy.

Test slow and fast swaps, drag back to cancel, release outside, and drop multiple Tracker items onto empty and occupied tiles. Check both setup and desktop modes. Tracker drops must not replace existing shortcuts or consume the file picker target.
