---
key: StartDeathFrame
summary: The first frame of a vehicle's death animation in its SHP file, counted from 0.
section: destruction-and-debris#vehicle-wrecks
see_also: ["DeathFrames", "DeathFrameRate", "MaxDeathCounter", "Facings"]
when_omitted:
  kind: computed
  note: "`Facings` × (`WalkFrames` + `FiringFrames` + 1)"
---

The default only fits if the death animation comes right after the walking, firing and standing frames, with one standing frame for each direction. For any other SHP, such as one without standing frames, set the frame yourself.
