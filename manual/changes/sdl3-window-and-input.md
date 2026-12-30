---
title: The window, mouse and keyboard now use SDL 3, and the window can move to other displays
category: internal
release: 0.2.0
targets: []
credit: [ZivDero]
---

The game window and the input from mouse and keyboard now go through the SDL 3 library. The size and position of the window and the look of the mouse pointer are the same as before, and saved hotkeys still work.

**Window:**

- In a window, the game can now be dragged to another display or partly off the screen. Before, it couldn't leave the primary display.
- The display no longer turns off while the game window has the focus. The screen saver was already blocked before.
- Alt and F10 no longer activate the system menu of the window, and Alt+Space no longer opens it.
- Other programs can now use Ctrl+Alt+Shift+M, which the game used to reserve.

**Resolutions:** the display options now include the current resolution of the desktop even if Windows doesn't list it, as long as it is between 640 × 400 and 4096 × 4096. Resolutions that are only available with 256 colors or fewer are no longer listed.

**Text and keys:**

- The chat, the name for the high scores and the text boxes of the older dialogs now accept the characters of the keyboard layout, including accents typed with a dead key and text from an input method.
- The keyboard options now show the character that the layout has on a key, or an English name such as `Home` for keys without one. Before, they showed the names from Windows, in the language of Windows.

**Messages at the start:**

- If the window or the renderer can't start, or the game can't use its data or user folder, the message now has an error icon instead of a warning icon.
- The question about very low disk space now has a warning icon instead of a question mark, and its buttons are in the language of the game instead of the language of Windows. Escape now means No and closes the game. Before, it had no effect.
