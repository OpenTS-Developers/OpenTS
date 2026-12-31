---
title: Allow mods to change most menus and dialogs with the files in the ui folder
category: feature
release: 0.2.0
targets:
- type: system
  id: ui-files
  effect: added
- type: key
  id: BitmapSystemFont
  effect: added
- type: command
  id: fixed:main-menu-version
  effect: changed
- type: format
  id: keyboard-ini
  effect: changed
credit:
- ZivDero
---

Most menus and dialogs, including the classic main menu and the options, are now made with the files in the [`ui` folder](/systems/ui-files/) next to the executable. Before, they were in `Language.dll`, which no longer contains them. A mod can [replace each file](/systems/ui-files/#replacing-files) with its own copy in a folder that is searched before `ui`. The score screens, the graphical main menu and the sidebar don't use these files.

The screens have the same controls, layout, pictures, sounds and sliding animation as before. This is different:

- **Missing files:** if a menu or dialog can't load a file that it needs, an error message appears. Put the `ui` folder of the same version next to the executable again.
- **Missing pictures:** the screen opens anyway, with a plain color instead of the picture.
- **Skirmish menu:** it now opens even if there are no maps.
- **Keyboard:** when a player uses a menu with the keyboard, the selected control is highlighted until the next mouse click.
- **Letters:** text fields accept all characters, so names and messages can have Cyrillic, Greek or accented Latin letters.
- **Font:** with [`BitmapSystemFont=no`](/keys/bitmapsystemfont/) in `sun.ini`, the lists, text fields, tooltips, hotkey fields and group headings of the menus use a TrueType font. With `yes`, they use the old bitmap font, but only while the picture isn't [scaled](/systems/game-options/#scaling).
- **Hotkeys:** Cancel on the [Keyboard screen](/formats/keyboard-ini/#keyboard-screen) now discards all changes since the screen opened or the player last confirmed a reset. Before, they were kept if there was no `keyboard.ini`. A reset to the default hotkeys takes effect as soon as the player confirms it, and Cancel doesn't undo it.

Recordings from earlier versions can't be played anymore.
