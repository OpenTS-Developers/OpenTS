---
key: Crates
summary: Whether the option Crates is on by default in the skirmish menu and the LAN lobby.
section: starting-forces#default-options
when_omitted:
  kind: value
  value: "yes"
---

Leave it at `yes`, because players can turn off crates in the menu. With `no`, a crate that is picked up isn't replaced, even if the players or a client turn on the option. Crates that disappear after a while are still replaced.

This also applies to `Crates=no` in a map.
