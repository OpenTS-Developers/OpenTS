---
command_id: launch:spawn
---

This is how most clients start the game. The file always has the name [`spawn.ini`](/formats/spawn-ini/) and is normally in the game's folder. If there is another one in the folder from [`-USERDIR`](/using/command-line/#user-directory), the game uses that one. Without the file, the game shows an error and exits.

In a multiplayer match, don't change or delete `spawn.ini` while the game is running. After the first save of a new match, the game copies it to [`Saved Games`](/formats/save-games/) as `spawnSG.ini`, so that a client can use this copy to continue the match later.

For a file with another name, or to get a result back from the game, use [`-LAUNCH`](/using/command-line/#launch).
