---
key: FiringSyncFrame1
summary: The countdown value at which the first primary-burst round leaves a vehicle or voxel aircraft.
see_also: ["FiringSyncFrame2", "FiringFrames", "StartFiringFrame", "Burst"]
when_omitted:
  kind: value
  value: "-1"
---

This setting times the first round of a primary-weapon burst to a firing animation on a vehicle or voxel aircraft. A shape-drawn or voxel vehicle uses its unit firing animation; an aircraft uses the configured voxel firing sequence. Other techno types read the key but do not use it to delay shots.

The value is matched against a countdown from `2 × FiringFrames − 1` to `0`. The displayed frame is the countdown divided by two, so each animation frame is held for two game frames and the run plays from its last frame toward its first. With `FiringFrames=12`, `FiringSyncFrame1=8` releases the round while frame 4 is drawn; frames 3 to 0 follow the shot.

```ini title="art.ini"
[DEFENDER] ; the Image ID of the stock Core Defender
FiringFrames=12    ; twelve frames in the firing run
FiringSyncFrame1=8 ; release the first round at frame 4
FiringSyncFrame2=3 ; release the second round at frame 1
```

With a configured sync value, the firing run starts before the shot and the round leaves as soon as the countdown matches. Without sync (`-1`), the round leaves without waiting for the animation, which then plays after the shot. A unit needs positive `FiringFrames`; a voxel aircraft also needs a valid firing HVA range.

The setting covers the primary weapon after any elite-weapon replacement, and only the first round of each [`Burst`](/keys/burst/). A weapon with `Burst=1` has only first rounds, so every shot is tied. [`FiringSyncFrame2`](/keys/firingsyncframe2/) covers the second round. The secondary weapon and later rounds are not tied to this setting.

:::caution[Use a countdown value the animation reaches]
Use a value from `0` through `2 × FiringFrames − 1`, or leave it at `-1`. The countdown never matches any other value, so the first round is not released. A unit with no [`FiringFrames`](/keys/firingframes/), or a voxel aircraft without a valid firing range, fires without sync.
:::
