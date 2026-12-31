---
format_id: keyboard-ini
title: KEYBOARD.INI
summary: The player's hotkeys, with the number of the key for each of them.
kind: file
filenames:
  - KEYBOARD.INI
source_files:
  - code/init.cpp
  - code/keyboard.h
  - code/options.cpp
---

This file contains the player's hotkeys. Players don't have to edit it: the [Keyboard screen](/formats/keyboard-ini/#keyboard-screen) in the options writes it. You only need to write one yourself to include [default hotkeys](/formats/keyboard-ini/#default-hotkeys) in a mod, or for the few keys that can't be assigned on this screen.

```ini title="keyboard.ini"
[Hotkey]
DeployObject=68         ; D
ToggleRepair=338        ; Shift+R
SelectView=577          ; Ctrl+A
```

| Part | Example | What to enter |
| --- | --- | --- |
| Hotkey | `SelectView` | "Name in KEYBOARD.INI" from the page of the [hotkey](/commands/), case-sensitive |
| Key | `577` | The [number of the key](/formats/keyboard-ini/#key-numbers), here `65` for A plus `512` for Ctrl |

The game reads the file when it starts and again when the player clicks Reset All.

Each hotkey normally has one key, and each key only one hotkey:

- If a hotkey is in the file twice, the later line is used.
- If two hotkeys have the same number, the first line is used. The [debug log](/using/debug-logging/) then says `KEYBOARD.INI binds key 65 again, to StopObject; the earlier binding stands.`, with the number and the hotkey that was ignored.

To remove a hotkey, delete its line or set it to `0`. This isn't enough for the [built-in keys](/formats/keyboard-ini/#built-in-keys).

`ToggleRadar` is the old name of [`Diplomacy`](/commands/diplomacy/) and still works.

## Key numbers

The easiest way to find a number is to assign the key on the Keyboard screen, click OK and look into the file. These are the most common ones:

| Key | Number |
| --- | --- |
| `A` to `Z` | `65` to `90` |
| `0` to `9` | `48` to `57` |
| `F1` to `F12` | `112` to `123` |
| Numpad `0` to `9` | `96` to `105` |
| Numpad `*`, `+`, `-`, `.`, `/` | `106`, `107`, `109`, `110`, `111` |
| Backspace, Tab, Enter, Escape, Space | `8`, `9`, `13`, `27`, `32` |
| Page Up, Page Down, End, Home | `33`, `34`, `35`, `36` |
| Left, Up, Right, Down | `37`, `38`, `39`, `40` |
| Insert, Delete | `45`, `46` |
| `;` `=` `,` `-` `.` `/` `` ` `` on a US keyboard | `186`, `187`, `188`, `189`, `190`, `191`, `192` |
| `[` `\` `]` `'` on a US keyboard | `219`, `220`, `221`, `222` |

For a key together with Shift, Ctrl or Alt, add these to its number:

| With | Add |
| --- | --- |
| Shift | `256` |
| Ctrl | `512` |
| Alt | `1024` |

You can add several of them: Ctrl+Shift+A is `65 + 512 + 256 = 833`.

Add `2048` to make a hotkey work when the key is released instead of pressed. Shift, Ctrl and Alt still have to be held then. This is only possible in the file, not on the Keyboard screen.

The digits and the `.` on the numpad only have these numbers while Num Lock is on and Shift isn't pressed. Otherwise they work as arrow keys, Home, End and so on, and have the numbers of these keys.

The numbers are the virtual-key codes of Windows. Lists of them are often hexadecimal, such as `0x41` for A. Write this as `$41` or `65`, because the game doesn't understand `0x41`.

## Built-in keys

These keys work even without a `keyboard.ini`:

| Key | What it does | How to change it |
| --- | --- | --- |
| Escape | [Options Menu](/commands/options/) | Not possible |
| Delete | [Delete Waypoint](/commands/deletewaypoint/) | Only until the game is closed |
| Space | Opens the options too, or [pauses](/commands/replaypause/) a replay | Use Space for another hotkey. For replays, give Pause Replay another key |
| Enter | [Message to All](/commands/chattoall/) | Give this hotkey another key, or use Enter for another hotkey |
| Backspace | [Message to Team](/commands/chattoallies/) | In the same way as Enter |
| `F1` to `F8` | [Messages](/commands/fixed-multiplayer-message/) in multiplayer | Not possible |

Every time the game starts, it assigns Escape and Delete again, even if the file uses them for other hotkeys.

## Default hotkeys

Apart from the built-in keys, the game only knows the hotkeys in `keyboard.ini`. If it doesn't find the file, the other hotkeys don't have any keys, and the debug log says `Unable to load KEYBOARD.INI`.

To give players default hotkeys, include a `keyboard.ini` with your mod. Put it into a [MIX file](/formats/mix/) or into a folder from [`SearchPaths`](/formats/opents-ini/), such as `INI`. Don't put it directly into the game's folder: without a [user folder](/using/game-data/#keeping-the-data-somewhere-else), the Keyboard screen overwrites and deletes the file there.

As soon as players have saved their own hotkeys, only their file is used. The two files aren't combined, so if a new version of your mod adds hotkeys, these players have to assign them or click Reset All.

## Keyboard screen

Players find it in the options, both in the main menu and during the game.

- **Assign a key:** select a hotkey, press the new key and click Assign. If another hotkey is shown under "Currently assigned to", it loses this key.
- **Remove a key:** select the hotkey and click Assign without pressing a key.
- **OK:** writes the file into the user folder, or into the game's folder if there is none. Comments, unknown entries and everything that was changed in this file by hand since the game was started are lost.
- **Reset All:** asks first, then deletes the player's file and loads the default hotkeys of the mod. Delete, Enter and Backspace may only work again after a restart of the game.

Enter, Escape and Tab can't be assigned here. Enter and Tab can be used in the file.

:::caution
Reset All deletes the file and changes the hotkeys immediately, even if the player then clicks Cancel. Without default hotkeys in another `keyboard.ini`, the old ones only work until the game is closed. After that, only the [built-in keys](/formats/keyboard-ini/#built-in-keys) are left. To save the old hotkeys again, click OK before leaving the screen.
:::

## Using hotkeys

- A hotkey works once each time it is pressed, or released if you have added `2048` to its number. Holding the key down doesn't repeat it, so a hotkey for scrolling only moves the view a little.
- While the player is typing a message, no hotkeys work.
- Hotkeys that give orders work on the player's own units and buildings, and on an ally's if they have granted [shared control](/systems/chat/#shared-control).
- Observers can use the hotkeys for the view, screenshots, music, messages and the diplomacy panel, but not those for orders and production.
