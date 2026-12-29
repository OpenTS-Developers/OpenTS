---
key: VeteranLevel
summary: Rank of the units in a team of reinforcements.
section: ai-team-production#reinforcements
when_omitted:
  kind: value
  value: "1"
---

| Value | Rank |
| --- | --- |
| `0` | [Below rookie](/systems/veterancy/#promotion-without-kills) |
| `1` | Rookie |
| `2` | Veteran |
| `3` | Elite, if [`VeteranCap`](/keys/veterancap/) is at least `2`, otherwise normally veteran |
