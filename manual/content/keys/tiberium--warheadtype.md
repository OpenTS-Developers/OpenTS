---
key: Tiberium
scope: warheadtype
label: Warheads
summary: Lets the warhead destroy Tiberium and set off chain reactions in it, if the overlay has ChainReaction=yes.
section: tiberium#chain-reactions
see_also: ["ChainReaction"]
when_omitted:
  kind: value
  value: "no"
---

Even if the Tiberium doesn't explode, every 10 points of the weapon's damage remove one growth stage from the cell.

Sonic weapons don't need this setting. They can set off the Tiberium in all cells that their wave passes.
