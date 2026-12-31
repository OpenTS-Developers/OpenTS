---
key: ExpireAnim
scope: voxelanimtype
label: Voxel animations
summary: The explosion that plays where this debris comes to rest or its time runs out. Without it, there is no explosion damage.
section: debris#landing
see_also: ["Damage", "Warhead", "ExpireSound", "Duration"]
when_omitted:
  kind: value
  value: none
---

If this animation has a [`Damage`](/keys/damage/#scope-animtype) of its own, the debris does this damage in addition, with the [`Warhead`](/keys/warhead/#scope-animtype) of the animation or the one in [`FlameDamage2`](/keys/flamedamage2/).

To leave a crater or a burn mark on the ground, set [`Crater`](/keys/crater/#scope-animtype) or [`Scorch`](/keys/scorch/) on this animation.
