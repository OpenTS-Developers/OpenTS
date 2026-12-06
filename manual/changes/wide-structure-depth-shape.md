---
title: Draw structures six or more cells wide with the depth shape
category: fix
release: 0.3.0
targets:
- type: key
  id: ZShapePointMove
  effect: changed
credit:
- ZivDero
---

Structures six or more cells wide were drawn without the shared building depth shape, except while fogged. They now use it under the same conditions as narrower structures, so they cover neighboring objects by the same rule, and `ZShapePointMove` applies to them.
