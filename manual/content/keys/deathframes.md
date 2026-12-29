---
key: DeathFrames
summary: Number of frames in the death animation of an SHP vehicle. With 1 to 127, the vehicle leaves a wreck before it explodes.
section: destruction-and-debris#vehicle-wrecks
see_also: ["StartDeathFrame", "DeathFrameRate", "MaxDeathCounter", "CrewEscape"]
when_omitted:
  kind: value
  value: "0"
---

The maximum is `127`. Values from `128` to `256` turn the wreck off.

A vehicle that leaves a wreck loses its passengers, its crew and a [vehicle thief](/systems/capture/#vehicle-thieves) inside. It also never sinks when it is destroyed, doesn't drop a [crate](/keys/carriescrate/), and EVA doesn't announce its loss.

Don't use the trigger action [Destroy attached building](/mapping/actions/taction-destroy-object/) on such a vehicle, or the game can hang.

A voxel vehicle also leaves a wreck with this setting, but without an animation.
