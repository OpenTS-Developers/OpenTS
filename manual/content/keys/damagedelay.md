---
key: DamageDelay
summary: How often low power damages buildings, in minutes at 15 fps.
section: power#damage
when_omitted:
  kind: value
  value: "1"
---

To turn the damage off, set a time that no match reaches, such as `100000`. With `0` or a negative number, the buildings are damaged in every frame.

The time also runs while there is enough power. So the first damage can come right after low power begins, or only after the whole `DamageDelay`.

Neither [`Powered=no`](/keys/powered/) nor switching a building off protects it from this damage.
