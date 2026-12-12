# Nintendo 3DS build

Goemon 64: Recompiled (Mystical Ninja Starring Goemon) for the Nintendo 3DS
family, with stereoscopic 3D. A New 3DS or New 2DS XL is recommended; an Old
3DS or 2DS runs it at a lower frame rate (see Performance). The renderer and
platform layer are [rt64-3ds](https://github.com/oneup03/rt64-3ds)
(`lib/rt64-3ds`).

## Installing

Download the latest build from the [releases page](https://github.com/oneup03/Goemon64Recomp3D/releases/tag/rolling):

- **CIA** (`Goemon64Recompiled3D-3ds.cia`): install it with FBI or
  another CIA installer, or scan the QR code below with FBI
  (Remote Install > Scan QR Code; the code stays the same for each new
  build). It appears on the HOME Menu as "Goemon
  64: Recompiled 3D". On an Old 3DS or 2DS, use the CIA (see Performance).
- **.3dsx** (`Goemon64Recompiled3D-3ds-<commit>.zip`): extract it to the root
  of the SD card and start `3ds/Goemon64/Goemon64.3dsx` from the Homebrew
  Launcher.
- **.3dsx alone** (`Goemon64.3dsx`): the same program without the zip. Put it
  in `sdmc:/3ds/Goemon64/` (over the zip's copy, to update) or in
  `sdmc:/3ds/`: either way the game keeps its ROM, settings and saves in
  `sdmc:/3ds/Goemon64/`. Keep only one copy, or the Homebrew Launcher lists
  the game twice.

![QR code for FBI: the latest CIA](https://github.com/oneup03/Goemon64Recomp3D/releases/download/rolling/Goemon64Recompiled3D-3ds-QR.png)

Both use the same folder and need your own ROM: the US version of Mystical
Ninja Starring Goemon (the 16 MB file the desktop version asks for), at
`sdmc:/3ds/Goemon64/mnsg.us.z64`. Extract it first if it came in a zip. A
.v64 or .n64 file works too: the game converts it to .z64 the first time.
If there is no `mnsg.us.z64`, the game looks for the ROM under any name in
`sdmc:/3ds/Goemon64/`, the folders inside it, `sdmc:/3ds/` and the SD card's
root, and moves it into place. When the ROM is missing or isn't the right
one, the touch screen says why (another version, an archive, a damaged
copy) and lists what else is in the folder.

Sound needs nothing more: the game brings its own DSP firmware, OpenDSP
(BSD 2-Clause, Copyright (c) 2026 Cellenseres; its licence is
`OpenDSP-LICENSE.txt` in the release zip), which also plays the game's
reverb. Should it fail to start, the game falls back to the console's own
firmware at `sdmc:/3ds/dspfirm.cdc`, without reverb: dump that once with
Luma3DS (the Rosalina menu, L + D-pad down + SELECT, then Miscellaneous
options > Dump DSP firmware).

On the SD card, once installed and played:

```
sdmc:/
  3ds/
    Goemon64/
      Goemon64.3dsx            the program (not needed with the CIA installed)
      mnsg.us.z64              your ROM
      README.md, *-LICENSE.txt this file and the licences (release zip)
      saves/mnsg.us.bin        your saved games
      settings.ini             the settings
      log.txt                  the log (the Game page's Log level)
      screenshots/             screenshots (hold SELECT)
```

## Controls

| 3DS | N64 |
|---|---|
| A / B | A / B |
| L | Z |
| R | R |
| START | START |
| X, D-pad up | C-Up |
| Y, D-pad down | C-Down |
| ZL, D-pad left | C-Left |
| ZR, D-pad right | C-Right |
| Circle Pad | analog stick |
| C-Stick | the camera: left/right turn it, up/down zoom (or the plain C buttons: Controls settings) |

The Controls page maps each button (A, B, X, Y, L, R, ZL, ZR and the
D-pad's directions) to any N64 button, adds up to two N64 buttons on the
touch screen, can turn off C-Stick up and down, and resets it all with
Reset controls. An Old 3DS has no C-Stick, ZL or ZR, so their rows are
only on a New 3DS. The Game page's Performance monitor setting hides the
bottom screen's frame rate and text (off by default, so it doesn't cover
the HUD); touch buttons stay. The Game page
also sets each screen's brightness.

The game never reads the N64's L or D-pad. R with the C buttons moves the
camera (C-Left/Right turn it 45 degrees, C-Up/Down zoom), and the camera
swings back behind Goemon whenever he stands still. The C-Stick turns it
smoothly instead: push it left or right and the camera stays where you
leave it, until a tap of R swings it back behind Goemon (and the game's own
swing returns). Up and down zoom, holding R and pressing C-Up or C-Down for
you.

For the first-person view, zoom all the way in and press C-Up once more
with R held (or keep pushing the C-Stick up); the Circle Pad looks around,
and C-Down with R (or the C-Stick down) leaves it. Two rows on the Controls
page set the directions, against the N64 game's: **Invert 1st-person view**
(Off, Left/right, Up/down, or Both, the default) and **Invert 3rd-person
camera** (off by default), which turns the camera the other way for the
C-Stick and for R with C-Left and C-Right.

SELECT opens the settings on the bottom screen: the 3D page (see Stereo
3D), the Controls page, the Game page (frame rate, sky, Audio off or at Low
or High priority, music and sound volume, where the HUD goes, screen
brightness, and how much goes to `log.txt`: Log level) and the Mods page
(see Mods). Settings are kept in `settings.ini`.

The status bar and the map are on the touch screen by default, over the
pause screen's blue backdrop, leaving the top screen to the game; the Game
page's HUD row puts them back on the top screen, and while the settings are
open they show there too. On the touch screen the map is always up in towns
and fields (C-Right no longer hides it; talking and cutscenes still do), at
the top left, with any touch buttons beside it. In the castles it shows the
floor you're on, as the pause screen's map does once you have that castle's
map: the rooms you've been in, the one you're in pulsing red, north up.
Dialogue, menus and the Impact battles stay on the top screen.

Holding SELECT for a second saves a screenshot of both screens to
`screenshots/`, or with the Game page's Hold SELECT on Debug Capture, a
frame capture (`gfx_task.bin`) for bug reports.

HOME opens a quit prompt on the touch screen instead of the HOME Menu: X
quits (not A, so a press meant for the game's own menus can't), B (or HOME
again) goes back to the game, which waits meanwhile.
Quitting writes the game's last save first. Where there is no HOME Menu
behind the game (an Old 3DS running the CIA, see Performance), quitting
restarts the console into it, and POWER opens the same prompt. Closing the
lid puts the console to sleep as usual, and the game and its music carry
on when it's opened. Luma3DS's Rosalina menu (L + D-pad down + SELECT)
opens during play; that SELECT doesn't open the settings.

## Stereo 3D

The console's 3D slider turns the 3D on and sets how strong it is; with
the slider down the game draws one image. The settings' 3D page tunes it:

| Setting | What it does |
|---|---|
| 3D depth | The separation between the eyes at the top of the slider, up to 300% (default 50%). Raise it for more depth, lower it if the image is hard to focus. |
| Convergence | How far into the scene the screen's plane sits (default 2.0): things nearer than it come out of the screen, things beyond it go in. |
| HUD depth | Where the HUD, menus and text sit (50, the default, is on the screen's plane; higher brings them out of the screen, lower pushes them in). |
| Auto convergence | On by default: when something comes close to the camera (a wall, a character in a close-up, the zoomed camera), the screen's plane moves nearer so it doesn't pop out too far. Convergence stays the farthest it goes. |
| Comfort target | How far out of the screen Auto convergence lets near things come (0 by default; higher for more pop-out, lower to keep everything behind the screen). |
| Ghost reduction: contrast, Ghost black floor | Ease ghosting (a faint double image of high-contrast edges on some screens) by softening contrast and lifting blacks. Off by default (100% and 0%). |
| 2D at 800 px | Off by default. With the 3D slider down, the top screen shows the game at 800x240, twice the detail across; raising the slider switches back to 3D. The few menus that copy the picture behind them stay at 400. Not on the original 2DS, whose screen can't. |

The Game page's Sky row picks the sky: 3D (a sky that wraps around the
scene and sits at its depth, the default on a New 3DS) or Flat (the game's
own scrolling backdrop, the default on an Old 3DS, where it costs far less).
The game's painted backdrops stay at the far distance, and menus and text
sit at the HUD depth.

## Performance

**New 3DS / New 2DS XL:** 60 fps most of the time. The game itself runs at
30, and by default an interpolated frame is drawn between each two of its
frames (the Game page's Frame rate: 60 interp., like the desktop version's
high frame rate); the heaviest areas drop back toward 50, and a scene too
heavy to draw twice in time falls back to 30 for that frame. Set Frame rate
to Game for the original rate (30 in play and menus, 60 in many cutscenes),
or 30 fps for at most 30. Audio starts at High priority: when the sound
queued for the speakers runs short, the game's audio work interrupts the
rest of the game, which keeps the music at its tempo.

**Old 3DS / 2DS:** runs at about 20-30 fps where the game asks 30, lower in
the heaviest scenes. It starts with Frame rate at 30 fps, as it can't afford
the frames in between, the Sky at Flat, and Audio at Low priority, which
never interrupts the game for its sound: a little faster, and the music may
run a little slow (High priority keeps it at tempo). Install the CIA rather
than running the .3dsx: the CIA asks an Old 3DS for 80 MB, enough to hold
the 16 MB ROM in memory (the console restarts when the game closes). The
.3dsx gets only the Homebrew Launcher's 64 MB, so it reads the ROM from the
SD card as it needs it, with slower loads.

## Mods

Mods for Goemon 64: Recompiled are built in, on the settings' Mods page. Two
of them don't work together: the Mod row picks one or Off (Redub until it is
changed), and the choice takes effect the next time the game starts.

- **Redub** (klorfmorf and abyssonym; CC0): restores the Japanese voice
  acting the international releases removed from the opening and ending
  cutscenes and the D'Etoile knockout. Those scenes keep their English text.
  <https://github.com/klorfmorf/MNSGRecompRedubMod>
- **Deutsch** (Mekurukid; MIT, `Goemon64-DE-LICENSE.txt`): the German fan
  translation, Deutsche Übersetzung v1.0.11 (release v0.8.5-beta). It is a
  patch to the game's text, applied to each file as the game loads it.
  <https://github.com/Mekurukid/Goemon64-DE>

The others switch on and off on their own rows, at once:

- **Enable Boss Rush** (Killzbro / 8AE; CC0): the Option menu always offers
  Consecutive Fighting! Large Boss, the Impact boss rush, without the 45
  Fortune Dolls. <https://github.com/8AE/mnsg-enable-boss-rush>
- **Fast Travel** (Killklli; CC0): the dragon's flight between areas lasts
  about 3 seconds instead of 25 (the mod's v1.0.0, which needs no button).
  <https://github.com/Killklli/MNSGRecompModFastTravel>
- **Custom Fish** (8AE; CC0): sets how many fish each stage of the fishing
  quest needs (its options on the Mods page; the game's text still says
  8, 5 and 3). <https://github.com/8AE/mnsg-custom-fish>
- **Intro Lyrics** (ZettaHakai; CC0): the opening song's lyrics as romaji,
  karaoke, the original or none. <https://github.com/ZettaHakai/MNSGIntroLyrics>
- **Attack While Moving** (sirdankz): keep moving during ground pipe attacks.
  <https://github.com/sirdankz/MNSG_AttackWhileMoving>

The mods folder isn't used: other mods can't be added on the 3DS.

## AI use

The 3DS port, including this build's code and documentation and the
rt64-3ds renderer it uses, was written with the help of AI tools (Claude),
under the developer's direction and with their testing on real consoles.

## Building

Needs devkitARM with libctru, citro3d and picasso; makerom and bannertool
for the CIA; clang with the MIPS target and ld.lld for the patches; a host
C++20 compiler, CMake and Ninja; the submodules
(`git submodule update --init --recursive`); and, as for the desktop build,
the decompressed US ROM `mnsg.us.decompressed.z64` at the repository root
(the recompiler's input; the game itself runs from the retail ROM).

```sh
make -C platform/3ds nmr-patch host-tools   # once: runtime patch series, recompiler, mod_bake
make -C platform/3ds codegen                # fetch and bake the mods, recompile the ROM and the patches
make -C platform/3ds cia                    # build-3ds/Goemon64Recompiled3DS.3dsx and .cia
```

`cia` doesn't rebuild the patches: after changing `patches/`, run
`make -C platform/3ds patches` first. `RT64_3DS=<path>` uses an rt64-3ds
checkout other than `lib/rt64-3ds`.
`make -C platform/3ds` without a target builds only the .3dsx;
`make configure CMAKE_ARGS=-DGOEMON_NULL_RENDERER=ON` and a build give one
that draws nothing (bring-up). The header of `platform/3ds/Makefile` lists
the other targets. `codegen` downloads the built-in mods' releases
(`fetch_mods.sh`, pinned by SHA-256) into `build-mods/`, builds the one
without a release, Enable Boss Rush, from its submodule (`build_mods.sh`,
`mods.list`; the recursive update skips it, so fetch it with
`git submodule update --init --checkout platform/3ds/mods`), and bakes
them into `RecompiledMods/` (rt64-3ds `tools/mod_bake`). `make codegen`
rebuilds the patches with `GOEMON_3DS` into `patches/build/` and
`RecompiledPatches/`, which the desktop build shares; it regenerates its own
when it is next built. The `build-3ds` job in
`.github/workflows/release.yml` runs the same steps in devkitPro's container.

`tests/` holds input scripts for unattended runs in Azahar (rt64-3ds's
`tools/azahar-run.sh --script`): `boot.txt` (the first start; null
renderer), `title.txt`, `newgame.txt` and `gameplay.txt` (from the title
into Oedo Town, a walk and camera turns).
