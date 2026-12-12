# Changelog

## 2026-12-12

### New
- **Invert the camera**: two rows on the Controls page. "Invert 3rd-person camera" turns it the other way, for the C-Stick and for R with C-Left and C-Right. "Invert 1st-person view" flips left/right, up/down or both. It starts on Both; set it to Off for the N64 game's directions.
- **2D at 800 px** on the 3D page: with the 3D slider down, the top screen shows the game at 800x240, twice the detail across. Raising the slider switches back to 3D. Screenshots taken in it are 800x480. Not on the original 2DS, whose screen can't.
- **3D depth goes up to 300%.**
- **The ROM is easier to set up**: a .v64 or .n64 dump is converted to .z64 the first time. If `sdmc:/3ds/Goemon64/mnsg.us.z64` is missing, the game looks for the ROM under any name in `3ds/Goemon64/`, the folders inside it, `3ds/` and the SD card's root, and moves it there. If it still can't start, the touch screen says why: no file, a zip to extract, another game or version, or a damaged copy.

### Fixed
- The game freezing for several seconds when it saves, while the SD card was slow to write.
- A screen brightness set on the Game page staying on after quitting. The screens go back to the system's brightness at exit.
- The settings menu's 3D page not showing that it has more rows below.

## 2026-11-12

### New
- **The .3dsx on its own**: the release also has `Goemon64.3dsx`, so the Homebrew Launcher version updates without the zip: put it in `sdmc:/3ds/Goemon64/` over the old one.
- **One CIA name**: the CIA keeps one name from build to build, `Goemon64Recompiled3D-3ds.cia`, so its download link and QR code no longer change.

## 2026-11-11

### New
- **A proper backdrop for the bottom-screen HUD**: the pause screen's blue pattern now sits behind the status bar and map instead of plain black.
- **Space skies fill the whole view**: the starfield now carries on above and below instead of stopping at a hard edge partway up the screen.
- **Japanese voices (Redub) on by default** for new installs. Switch it off or pick the German translation on the Mods page; if you've already chosen, your choice is kept.
- Screenshots are numbered and never overwrite each other.

### Fixed
- The ending's space backdrop showing black blocks and stripes instead of the nebula.
- The 3D sky jumping around at the start of the space cutscene.
- The Impact cockpit going flat (2D) with the 3D on in parts of the battles.
- Flickering speckles where two surfaces overlap.

### Changed
- **The HOME quit prompt now quits with X instead of A**, so a press meant for the game's own menus can't quit by accident. B still goes back to the game.
- **The bottom-screen HUD takes less work to draw**: only the part that changed is redrawn, and its text and the blue backdrop are drawn by the GPU.

## 2026-11-01

### New
- **HUD and map on the bottom screen**, so the top screen is all game. The castles get a map of the floor you're on (once you've found that castle's map). You can move it all back to the top screen in the settings.
- **Smooth camera on the C-Stick**: turn it freely and it stays put. Tap R to swing it back behind Goemon.
- **Seven built-in mods** on the new Mods page: Japanese voices (Redub), German translation, Boss Rush unlocked, Fast Travel, Custom Fish, Intro Lyrics and Attack While Moving.
- **Sound works out of the box**: no more dumping your DSP firmware.
- **Remap any button**, add up to two buttons on the touch screen, and set each screen's brightness.
- **Quitting from the HOME button keeps your save.**
- The Luma3DS Rosalina menu now works while playing.

### Fixed
- Music speeding up after playing for a while.
- A crash when closing the lid.
- Black bars or sky showing at the sides in the Impact battles.
- Transparent effects and weapon trails looking solid.
- Holes in models in one eye with the 3D on.
- The sky turning white on Old 3DS after playing a while.
- End credits photo corruption.

### Old 3DS / 2DS
- Faster loading with the CIA (extended memory mode: the console restarts when you quit).
- Smoother play: wireless and background services pause while the game runs, and the game gets a slightly larger share of the CPU.
