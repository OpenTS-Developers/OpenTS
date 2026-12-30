---
key: Capturable
summary: Lets engineers capture a building, and spies enter it.
section:
  - capture#engineers
  - capture#spies
when_omitted:
  kind: value
  value: "no"
---

To protect a building from engineers, use `Capturable=no`. [`Repairable=no`](/keys/repairable/) doesn't stop them.

A deployed vehicle with `Capturable=yes`, other than a Construction Yard, can be taken over by engineers and by spies. This always takes only one of them, even if the game option Multi Engineer is on. Engineers also take over a deployed mobile war factory ([`IsMobileWar=yes`](/keys/ismobilewar/)) of an ally, although the cursor shows a repair.
