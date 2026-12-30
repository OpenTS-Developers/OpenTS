---
key: CrateRegen
summary: How long random crates lie in one place before they move, in minutes at 15 fps.
section: crates#random-crates
when_omitted:
  kind: value
  value: "10"
---

It doesn't change how many crates there are. With `0` or a negative number, all random crates jump to another place in every frame. For crates that hardly ever move, set a high number.

Crates that a map contains or that a vehicle has dropped don't disappear.
