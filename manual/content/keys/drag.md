---
key: Drag
summary: Speed that a levitating unit loses in every frame, in leptons per frame.
section: locomotors#thrust
see_also: ["IntentionalDeacceleration", "Acceleration", "MaxVelocityWhenHappy", "Locomotor"]
when_omitted:
  kind: value
  value: "0.05"
---

If it is as high as [`Acceleration`](/keys/acceleration/#scope-levitation-controls) or higher, the unit doesn't get faster during a thrust after the [`InitialBoost`](/keys/initialboost/). With `0`, it never gets slower by itself.

When the unit brakes for a target or destination, [`IntentionalDeacceleration`](/keys/intentionaldeacceleration/) is used instead.
