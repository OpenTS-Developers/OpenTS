---
command_id: launch:replay
---

Starts a replay from the folder `Replays`, for example. A relative path starts at the game's folder. If the path has spaces, put the whole option in quotes:

```text title="Command Prompt"
Game.exe "-REPLAY=Replays\2026-11-21 18-05-09 Tread Lightly.cncr"
```

The game shows what the player who recorded the replay could see. You can scroll and select units, but not give orders. To stop, leave the game in the options menu.

If the map or the game files have changed since the recording, the replay can go differently than the match. [Launch request](/formats/launch-request/#replay) explains which replays work and which map the game uses.
