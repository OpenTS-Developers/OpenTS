---
command_id: launch:launch
---

A launcher creates this [launch request](/formats/launch-request/) to start a mission or match, load a saved game or make a picture of a map. The game can write a result file for it. A relative path starts at the game's folder.

The game refuses to start with `-LAUNCH` together with [`-SPAWN`](/using/command-line/#spawn), [`-PICTURE`](/using/command-line/#picture), [`-PICTUREMAP`](/using/command-line/#picture-map), [`-PICTUREOUT`](/using/command-line/#picture-output), [`-TIME`](/using/command-line/#tournament-time) or `-SEED`.
