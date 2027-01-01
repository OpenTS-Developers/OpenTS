---
key: Crater
scope: animtype
label: Animations
summary: Makes the animation leave a crater on the ground.
section: terrain#craters-from-animations
see_also: ["Scorch", "Flamer", "Craters", "CraterLevel"]
when_omitted:
  kind: value
  value: "no"
---

The crater appears at the [largest frame](/keys/scorch/) of the animation. If this is the frame in [`Start`](/keys/start/), and `Start` is above `0`, there is normally no crater.

If there is Tiberium in the cell, it loses up to 6 growth stages, even if no crater fits there.

On [debris](/systems/debris/) and [meteors](/systems/debris/#meteors), it leaves no crater where they land. Set `Crater=yes` on their [`ExpireAnim`](/keys/expireanim/) instead.
