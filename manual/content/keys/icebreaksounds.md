---
key: IceBreakSounds
summary: Sounds the game picks from at random when ice breaks.
see_also: [IceCrackSounds, IceBreakingWeight, Icebreaker]
when_omitted:
  kind: context-dependent
  note: The game picks from the `IceCrackSounds` list.
---

```ini title="rules.ini"
[AudioVisual]
IceBreakSounds=ICECRAK1,ICECRAK2 ; sound IDs registered in SOUND.INI
```

Each time ice breaks, the game plays one sound picked at random from this list. The sound is placed at the cell that broke, so its volume depends on how far that cell is from the view.

Ice breaks in a theater whose [`IsIceGrowthEnabled`](/keys/isicegrowthenabled/) is `yes`. [`IceBreakingWeight`](/keys/icebreakingweight/) describes the breaks vehicles cause, and [`Icebreaker`](/keys/icebreaker/) the vehicles that break ice whatever their weight. An explosion that breaks ice plays the sound too. One break plays one sound, however many cells it opens.

While this list is empty, the game picks from [`IceCrackSounds`](/keys/icecracksounds/) instead. With both lists empty, a break is silent.

Each name must match a sound ID registered in [SOUND.INI](/formats/sound-ini/). Names that match nothing are dropped.
