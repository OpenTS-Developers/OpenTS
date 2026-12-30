---
command_id: launch:user-directory
---

With this, several players can use one copy of the game with their own settings and [saved games](/formats/save-games/). It also helps if the game is in a folder where it can't write:

```text title="Command Prompt"
Game.exe -USERDIR="D:\Tiberian Sun\Player 1"
```

The game creates the folder if it doesn't exist. If that fails, it shows a message and closes.

As long as the new folder has no `sun.ini` or `keyboard.ini`, the game uses the same ones as without the option. Saved games in the old folder no longer appear in the menu. To use them, move the folder `Saved Games` into the new one.

The game normally looks for its other files here first too, so a `rules.ini` in this folder is used [instead of the normal one](/formats/opents-ini/#the-order-files-are-searched-for-in). [Crash reports](/using/crash-reports/) and `mpstats.txt` are still written to the game's own folder. [Out-of-sync reports](/using/out-of-sync-reports/) are written there too if the game can't create the debug folder.
