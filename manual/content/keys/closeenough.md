---
key: CloseEnough
summary: "How close to its destination a unit stops when a friendly unit is in the way, in cells."
section: movement-and-terrain#blocked-units
see_also: [Stray]
when_omitted:
  kind: value
  value: "2.5"
  note: "640 leptons."
---

With a low value, the units of a group that is ordered to one place keep pushing each other around. With a high one, they stop far away from it.

With `0`, units don't stop early for this reason. They also don't stop early if their destination is at least two height levels higher or lower, such as on a bridge above them.

When members of a team look for a free cell near their destination, they use [`Stray`](/keys/stray/) instead.
