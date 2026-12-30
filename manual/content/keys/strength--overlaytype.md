---
key: Strength
scope: overlaytype
label: Overlays
summary: The damage that a hit needs to always take a damage level from this wall. A weaker hit only has a chance to.
section: walls-and-gates#wall-damage
see_also: ["DamageLevels"]
when_omitted:
  kind: value
  value: "1"
  note: Every hit that does damage then takes a level.
---

The chance that a weaker hit counts is its damage / (`Strength` + 1), so with half of `Strength`, about every second hit counts. The damage of several hits isn't added up. With `0`, every hit counts.
