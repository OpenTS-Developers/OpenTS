---
key: Tiberium
scope: overlaytype
label: Overlays
summary: Makes the overlay Tiberium.
section: tiberium#overlays
see_also: [ChainReaction, Image]
when_omitted:
  kind: value
  value: "no"
---

A new overlay doesn't add a new [type of Tiberium](/systems/tiberium/#tiberium-types), because each type uses one of [four fixed sets](/keys/image/#scope-tiberium). Any other overlay with `Tiberium=yes` belongs to the first type in `[Tiberiums]`.
