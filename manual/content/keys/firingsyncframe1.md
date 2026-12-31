---
key: FiringSyncFrame1
summary: The point in the firing animation at which a vehicle fires its first or only shot.
section: weapons#firing-animation
see_also: ["FiringSyncFrame2", "FiringFrames", "StartFiringFrame", "Burst"]
when_omitted:
  kind: value
  value: "-1"
---

The animation plays backward and shows each frame for two game frames. To fire on a certain frame, multiply its number by two. The first firing frame in the file is `0`.

If the value is too high for [`FiringFrames`](/keys/firingframes/), the vehicle never fires its primary weapon.
