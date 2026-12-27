#pragma once
static constexpr char kManualText[] = R"HIVE(The Hive Launcher
Bee Happy Software   /   Version 0.1.17   /   Haiku OS

1 | The Hive Launcher
Your first shortcut in three clicks

Open the launcher
If you installed the package, choose The Hive Launcher from Deskbar’s Applications menu. Building from source? See page 5. A fresh hive has seven empty tiles. If you used HexDock before, you may see your existing shortcuts instead.

Add an application or file
Click a + tile, select an application or document and confirm your choice. Click its new icon to open it. Hover to see the shortcut name above its full path, even with magnification and highlighting off. Press a shortcut to spin its icon once. Dragging stops the spin. Right-click and open Settings to change Spin on press, Magnify on hover or Highlight on hover. Click Apply.

Add a folder
Right-click an empty tile and choose Shortcuts > Add folder. Open the folder’s parent, select the folder and click Add folder. Click the new shortcut to open it in Tracker. If the chosen tile is full, the launcher uses another free tile or adds one.

Find your way around
Page 2 covers moving and removing shortcuts. Page 3 covers colour, gradients and sizing. Page 4 explains desktop copies. Page 5 covers building, backups and repairs. Right-click and choose Help > User manual to read this guide in the launcher.

2 | Shape your hive
The shortcut moves. The tile keeps its appearance.

Move or swap
Drag a shortcut to a green target. Release over + to move or over another shortcut to swap. Release outside to cancel. Custom icons travel with shortcuts. Tile colours and sizes stay put. You can also drop files, folders or apps from Tracker onto a tile. Occupied targets use a free or new tile.

Add a hexagon
Right-click the tile you want to build from and choose Add hexagon. Choose one of the six sides shown above. Occupied sides are dimmed. To fill a hole, start at a neighbouring tile and choose the side that faces the gap.

Remove just the shortcut
Choose Shortcuts > Remove shortcut. The tile returns to a + and keeps its colour, fill and size. The original application, document, folder and custom image stay on disk.

Remove the whole tile
Choose Remove hexagon or Remove hexagon and shortcut. This takes effect immediately. The hive recentres and leaves the gap in your pattern. The final hexagon cannot be removed. Clear its shortcut to start again with one empty tile.

3 | Make it yours
Right-click a hexagon and choose Settings.

Choose the scope first
Render style always affects the whole hive. For a single tile, leave Apply size and fill to all hexagons unticked. To edit every tile, tick it first, then pick your values. Switching scope resets both fields to Keep existing. Click Apply to save or Cancel to discard.

Size a tile
Icon and hexagon offers 16, 24, 32, 48 and 64 px. Each neighbour must be within two steps. Beside 24 px, you can choose up to 48 px. Between 16 and 64 px, only 32 px fits. The largest tile sets the spacing. The wheel shifts all sizes together, stopping at each limit.

Add colour and light
Right-click and choose Background colour for a preset or Custom RGB. Default restores the automatic colour. Under Settings > Background fill, choose Solid, Light from above, Light from left or Diagonal light. Choose Keep existing sizes to change only the fill.

Choose a personal icon
Choose Shortcuts > Use own icon and select a small image, such as a transparent 128 × 128 PNG. Keep the image where it is. To undo the change, choose Shortcuts > Restore Tracker icon. This changes only the launcher.

4 | On the desktop
A replicant is a borderless copy hosted by Tracker.

Place a desktop copy
Enable Show replicants in Deskbar. Find the small handle in the lower-right corner of the setup window and drag it to a clear part of the desktop. Dragging an icon moves only its shortcut. Once the copy appears, you can close the setup window.

Hide, move or remove
Turn off Show replicants to hide the handle. Turn it back on to move the hive by its handle. Right-click the handle and choose Remove replicant to remove the desktop copy. Right-click a tile instead to edit the hive.

Keep changes separate
Each new copy starts with the setup window’s current layout. Later changes belong to that copy. For example, adding a folder to the desktop hive does not add it to the setup window. Edit the copy you use most often.

Leave room for the hive
The desktop frame adjusts when you change the size or shape. Its transparent corners are still inside a rectangular view. Move the hive away from desktop icons if they become hard to click. Keep the launcher installed so Tracker can load it at login.

5 | Build and recovery
Keep your settings and custom images together when backing up.

Build on Haiku
Extract the source into a permanent folder. Open Terminal there and run make, then ./TheHiveLauncher. Use make check to verify the replicant entry point. To create an installable package, run make hpkg and look in dist/. The command does not install it.

Back up before upgrading
Close the setup window. Copy HexDock_settings and all files starting with HexDock_settings_replicant_ from ~/config/settings to a backup folder. Back up your custom icon images separately. Keep only one installed build with the original application signature.

Restore a saved layout
Close the setup window before restoring its file. For a desktop copy, keep the existing replicant in place. Restore its matching settings file under its original name before your next login. A newly created copy gets a different identifier.

Repair a missing shortcut or icon
Hover over the tile to check its target. If the file moved, clear the shortcut and add it again. A dash indicates an unavailable icon. If a custom image moved, choose it again or restore the Tracker icon. For the version number, open Help > About The Hive Launcher.
)HIVE";
