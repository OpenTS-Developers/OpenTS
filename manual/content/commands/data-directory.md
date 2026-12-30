---
command_id: launch:data-directory
---

Use this if the files of the original game aren't in the folder of `Game.exe`:

```text title="Command Prompt"
Game.exe -DATADIR="D:\Games\Tiberian Sun"
```

If the folder doesn't exist, the game shows a message and closes.

The game still looks in the folder of `Game.exe` too, and a file there is used instead of one with the same name in the data folder. If you use an [`opents.ini`](/formats/opents-ini/), it has to be in the data folder. The folders that it sets in `SearchPaths` are also inside the data folder.

Settings and saved games are written to the folder of `Game.exe`, or to the one from [`-USERDIR`](/using/command-line/#user-directory).
