---
key: VShift
scope: sounds
label: Sounds
summary: Makes the sound quieter by a random amount each time it is played, in percent.
section: sound-effects#several-samples
see_also: [FShift, Volume]
when_omitted:
  kind: value
  value: "0"
---

With `VShift=10`, each shot has between 90% and 100% of the [`Volume`](/keys/volume/#scope-sounds). It never makes the sound louder.

If the sound should always be at least a bit quieter, set two negative numbers: `VShift=-20 -5` is between 5% and 20% quieter. Positive changes leave the volume unchanged, so `VShift=-20 20` plays about half of the shots at full volume.

Use whole numbers only. `VShift=0.5` can make the sound completely silent.
