---
type: action
id: TACTION_PLAY_SOUND_AT
title: Play Sound Effect At...
summary: "Plays a sound at a waypoint."
valid_values:
  - "The position of the sound in [`[SoundList]`](/formats/sound-ini/#soundlist), counted from `0`."
  - "The waypoint, in [letters](/formats/scenario-triggers/#waypoints) in the last field."
related:
  - type: action
    id: TACTION_PLAY_SOUND
  - type: action
    id: TACTION_PLAY_SOUND_RANDOM
  - type: system
    id: sound-effects
---

Players normally only hear it if the waypoint is in or [near their view](/systems/sound-effects/#distance) when the action happens. Unless the sound loops without end, players don't hear it if they look there later.

A sound that [loops](/systems/sound-effects/#loops) without end (`LOOP` in `Control` and [`Loop=0`](/keys/loop/)) stays at the waypoint for the rest of the mission. Players hear a looping sound, such as the sound of a waterfall, whenever the waypoint is near their view. No action can stop it, so don't let the trigger fire again and again: at most 200 sounds of this action can exist at once.

```ini title="map file"
[Actions]
01000004=1,99,0,20,0,0,0,0,M ; sound 20 at waypoint M
```
