---
title: Game options
summary: "The options of the player, in the menus and in sun.ini: display, mouse, scrolling, game speed, autosaves, volume, and the name, country and color for multiplayer."
category: interface-controls
keys:
  - AutoSaveInterval
  - AutoScroll
  - BitmapSystemFont
  - Color
  - CursorScale
  - DetailLevel
  - Fullscreen
  - GameSpeed
  - Handle
  - IntegerScaling
  - PlayIntro
  - Renderer
  - ScaleMode
  - ScoreVolume
  - ScreenHeight
  - ScreenWidth
  - ScrollMethod
  - ScrollMultiplier
  - ScrollRate
  - Side
  - SimulateWhileUnfocused
  - SoundVolume
  - StretchMovies
  - SystemCursor
  - ToolTips
  - VoiceVolume
  - VSync
  - WindowHeight
  - WindowWidth
related:
  - type: system
    id: sidebar
  - type: system
    id: action-lines
  - type: system
    id: sound-effects
  - type: system
    id: music
  - type: system
    id: ui-files
  - type: format
    id: opents-ini
  - type: format
    id: keyboard-ini
---

The game stores the player's options in `sun.ini`, or in the file that a mod sets as [`Settings`](/formats/opents-ini/#the-files-it-reads). Most of them can be changed in the menus, and the others only in the file.

Edit the file while the game is closed. The game only reads it when it starts, and overwrites it when the options are saved, for example when the player leaves the options menu. This also removes all comments from the file.

To give players other defaults, put a `sun.ini` with only these settings into the [`INI` folder](/formats/opents-ini/#files-the-game-writes). It can't be in a MIX file. The game saves the options of the player in another folder, so an update of your mod doesn't overwrite them.

## Menus

"Game Settings" is called "Game Controls" during a game. The display options are only in the main menu.

| Option | In the menus | Setting |
| --- | --- | --- |
| Resolution | Display: Resolution Modes | [`ScreenWidth`](/keys/screenwidth/), [`ScreenHeight`](/keys/screenheight/) |
| Full screen or window | Only in the file | [`Fullscreen`](/keys/fullscreen/), [`WindowWidth`](/keys/windowwidth/), [`WindowHeight`](/keys/windowheight/) |
| Scaling of the picture | Only in the file | [`ScaleMode`](/keys/scalemode/), [`IntegerScaling`](/keys/integerscaling/) |
| Size of movies | Display: Stretch movies to fit resolution | [`StretchMovies`](/keys/stretchmovies/) |
| Intro movie | Only in the file | [`PlayIntro`](/keys/playintro/) |
| Direct3D, Vulkan or OpenGL | Only in the file | [`Renderer`](/keys/renderer/) |
| VSync | Only in the file | [`VSync`](/keys/vsync/) |
| Detail level | Game Settings: Visual Details | [`DetailLevel`](/keys/detaillevel/#scope-client-settings) |
| Tooltips | Game Settings: Tooltips | [`ToolTips`](/keys/tooltips/) |
| Font of the menus | Only in the file | [`BitmapSystemFont`](/keys/bitmapsystemfont/) |
| Mouse pointer in the menus | Display: Use the system mouse pointer | [`SystemCursor`](/keys/systemcursor/) |
| Size of the mouse pointer | Only in the file | [`CursorScale`](/keys/cursorscale/) |
| Scrolling at the edge of the screen | Game Settings: Edge Scrolling | [`AutoScroll`](/keys/autoscroll/) |
| Scrolling speed | Game Settings: Scroll Rate | [`ScrollRate`](/keys/scrollrate/) |
| Scrolling with the right mouse button | Game Settings: Scroll Coasting | [`ScrollMethod`](/keys/scrollmethod/) |
| Game speed | Game Settings: Game Speed | [`GameSpeed`](/keys/gamespeed/) |
| Pause while another program is in front | Only in the file | [`SimulateWhileUnfocused`](/keys/simulatewhileunfocused/) |
| Difficulty | Game Settings: Difficulty, only in the main menu | [`Difficulty`](/keys/difficulty/) |
| Autosaves | Only in the file | [`AutoSaveInterval`](/keys/autosaveinterval/) |
| Volume | Sound: Music Volume, Sound Volume, Voice Volume | [`ScoreVolume`](/keys/scorevolume/), [`SoundVolume`](/keys/soundvolume/), [`VoiceVolume`](/keys/voicevolume/) |
| Order of the music | Sound: Shuffle, Repeat, only during a game | [`IsScoreShuffle`](/keys/isscoreshuffle/), [`IsScoreRepeat`](/keys/isscorerepeat/) |
| Names on the cameos | Game Settings: Cameo Text, or Sidebar Text during a game | [`SidebarCameoText`](/keys/sidebarcameotext/) |
| Order of the cameos | Only in the file | [`SidebarSorting`](/keys/sidebarsorting/) |
| Action lines | Game Settings: Target Lines | [`UnitActionLines`](/keys/unitactionlines/) |
| Rally points with the force-move key | Only in the file | [`AltToRally`](/keys/alttorally/) |
| Background of the chat | Only in the file | [`TextBackgroundColor`](/keys/textbackgroundcolor/) |
| Name, country and color of the player | Menus for skirmish and LAN games | [`Handle`](/keys/handle/), [`Side`](/keys/side/#scope-multiplayer-settings), [`Color`](/keys/color/#scope-multiplayer-settings) |
| Hotkeys | Keyboard | In [`keyboard.ini`](/formats/keyboard-ini/) |

## Display options

The resolution determines how much of the map is visible. With a higher one, players see more of it, but on the same display, units, the sidebar and text look smaller:

```ini title="sun.ini"
[Video]
ScreenWidth=            ; integer, pixels
ScreenHeight=           ; integer, pixels
```

If one of these two lines is missing, the resolution is normally 640 × 480.

The menu lists the resolutions that the main display offers, from 640 × 400 to 4096 × 4096. In the file, you can also enter others. The game never changes the resolution of the desktop. It [scales](/systems/game-options/#scaling) its picture to the size of the display or the window instead.

### Window

The game normally fills the main display. It can also run in a window that players can move and resize:

```ini title="sun.ini"
[Video]
Fullscreen=yes          ; boolean, no: runs in a window
WindowWidth=-1          ; integer, pixels, -1 is the same as ScreenWidth
WindowHeight=-1         ; integer, pixels, -1 is the same as ScreenHeight
```

With `-1` for both, the window changes its size when the player chooses another resolution. If you set one or both sizes, the window stays as it is, and the game scales the picture to fit into it.

### Scaling

If the display or window is larger or smaller than the resolution, the game scales the picture. The proportions don't change, so there can be black bars at the sides:

```ini title="sun.ini"
[Video]
ScaleMode=PixelArt      ; PixelArt, Nearest or Linear
IntegerScaling=no       ; boolean, yes: enlarges only to 2, 3 ... times
```

For a sharp picture without black bars, leave `ScaleMode` at `PixelArt` and use a resolution that fits into the display a whole number of times, such as 960 × 540 on a display with 1920 × 1080.

### Movies

Full-screen movies normally play at their original size in the middle of the screen, with black around them. They can also fill the screen:

```ini title="sun.ini"
[Video]
StretchMovies=no        ; boolean, yes: resized to fit the screen

[Intro]
PlayIntro=yes           ; boolean, yes: plays the intro at the next start
```

Enlarged movies keep their proportions, so there can still be black bars. The one on the score screen always has its original size.

### Renderer

The game normally chooses between Direct3D, Vulkan and OpenGL by itself. Another choice can help if there are problems with the graphics driver:

```ini title="sun.ini"
[Video]
Renderer=0              ; integer, 0 to 4, 0 is automatic
VSync=no                ; boolean, yes: no tearing while the map scrolls
```

### Detail and text

A lower detail level hides or simplifies some effects, which can help on a slow computer:

```ini title="sun.ini"
[Options]
DetailLevel=2           ; integer, 0 to 2, higher shows more effects
ToolTips=yes            ; boolean, shows tooltips during a game
BitmapSystemFont=yes    ; boolean, no: uses a TrueType font in the menus
```

These options only change what this player sees. In multiplayer, everyone can have different ones.

## Mouse pointer

The mouse pointer is a green arrow in the menus. On the battlefield, it has other shapes, such as those for moving and attacking:

```ini title="sun.ini"
[Video]
SystemCursor=no         ; boolean, yes: Windows pointer instead of the arrow
CursorScale=0           ; integer, up to 8 times the size, 0 is automatic
```

By default, the pointer gets larger when the picture is [scaled](/systems/game-options/#scaling) to at least 1.5 times its size. The Windows pointer always has the size that is set in Windows.

A mod can replace the green arrow with its own `cursor.png` in the [`ui` folder](/systems/ui-files/).

## Scrolling

Players can scroll the map by moving the mouse pointer to the edge of the screen, or by dragging with the right mouse button:

```ini title="sun.ini"
[Options]
AutoScroll=yes          ; boolean, scrolls at the edge of the screen
ScrollRate=3            ; integer, 0 to 6, higher is slower
ScrollMethod=0          ; integer, 0 to 2, how dragging works
```

At the edge, the map scrolls faster the longer the pointer stays there, up to a maximum that depends on `ScrollRate`.

A mod can change the speed at the edge for all players:

```ini title="rules.ini"
[AudioVisual]
ScrollMultiplier=1      ; float, multiplies the speed at the edge
```

The [hotkeys](/commands/) for scrolling always move the map by the same distance. None of these settings changes that.

## Game speed

Missions run at the speed that the player has set, and so do saved missions and skirmish games that are loaded in the menu:

```ini title="sun.ini"
[Options]
GameSpeed=3             ; integer, 0 to 6, higher is slower
SimulateWhileUnfocused=no ; boolean, yes: no pause in the background
```

The menus for skirmish and LAN games also start with this speed, but the player or the host can choose another one there. A game that a client starts or loads has the speed from its [launch file](/formats/spawn-ini/).

In a mission or skirmish, players can change the speed in Game Controls or with the hotkeys [Increase Game Speed](/commands/increasegamespeed/) and [Decrease Game Speed](/commands/decreasegamespeed/). This also changes the setting. In multiplayer, every player can change it, but only in Game Controls. It then changes for all players, but not in their settings.

A speed chosen with the hotkeys or in the skirmish menu isn't saved immediately. If the player quits without opening the options, the old one is back at the next start.

Missions, skirmish games and [replays](/systems/replays/) pause while another program is in front, unless `SimulateWhileUnfocused` is `yes`.

## Autosaves

The game saves missions and skirmish games automatically:

```ini title="sun.ini"
[Options]
AutoSaveInterval=10800  ; integer, frames between two saves, 0 turns them off
```

There are five [files](/formats/save-games/#automatic-saves) for missions and five for skirmish games. The game uses them in turn, and after the fifth starts again with the first. After loading a save, it goes on with the next file. The interval begins again after every save, including the player's own, and after loading.

The setting has no effect in LAN games. A game that a client starts uses the interval from its [launch file](/formats/spawn-ini/) instead, and normally has no autosaves if the file doesn't set one.

## Volume

Movies and the voices of units have the volume of the sound effects, not the volume of EVA or the music:

```ini title="sun.ini"
[Audio]
SoundVolume=.7          ; float, 0 to 1, sound effects, unit voices, movies
VoiceVolume=1           ; float, 0 to 1, EVA and taunts
ScoreVolume=.5          ; float, 0 to 1, music
```

In the Sound menu, players hear a change immediately. There is no way to cancel it: even Escape doesn't bring the old volume back. The OK button also rounds all three volumes to steps of `.1`.

## Player profile

The menus for skirmish and LAN games start with the name, country and color that the player used last:

```ini title="sun.ini"
[MultiPlayer]
Handle=[NONAME]         ; string, name of the player
Side=                   ; HouseType with Multiplay=yes
Color=0                 ; integer, 0 to 7
```

A game that a client starts uses the players in its [launch file](/formats/spawn-ini/) instead and doesn't change these settings.
