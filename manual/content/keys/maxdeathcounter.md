---
key: MaxDeathCounter
summary: Time from the destruction of a vehicle with DeathFrames until its wreck explodes, in frames.
section: destruction-and-debris#vehicle-wrecks
see_also: ["DeathFrames", "DeathFrameRate", "StartDeathFrame"]
when_omitted:
  kind: computed
  note: "The default of `StartDeathFrame` plus `DeathFrames`."
---

The default doesn't take [`DeathFrameRate`](/keys/deathframerate/) into account, so it can be too short for a slow animation. It also doesn't change with your own [`StartDeathFrame`](/keys/startdeathframe/).

With `0`, the wreck explodes immediately.
