---
key: CrateMaximum
summary: Most random crates at the start of a skirmish or multiplayer game.
section: crates#random-crates
when_omitted:
  kind: value
  value: "255"
---

If it is lower than [`CrateMinimum`](/keys/crateminimum/), `CrateMaximum` is used.

It doesn't limit how many crates there are later. Even with `0`, picking up a crate from the map or a vehicle normally adds a random one. To play without random crates, turn off the game option [`Crates`](/keys/crates/).
