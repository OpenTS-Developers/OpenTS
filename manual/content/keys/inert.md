---
key: Inert
summary: Turns off all damage from weapons and explosions in a mission.
section: warheads#immunity
when_omitted:
  kind: value
  value: "no"
---

Healing weapons don't heal either, and explosions don't damage walls or bridges or make craters. Units still fire at each other.

[Damage that ignores `Immune`](/keys/immune/#scope-aircrafttype) still works.

Skirmish and multiplayer maps ignore this setting. To test it there, start a Debug build with [`-XI`](/using/command-line/#inert).
