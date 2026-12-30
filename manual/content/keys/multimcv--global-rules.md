---
key: MultiMCV
scope: global-rules
label: Global setting
summary: Lets a Construction Yard build for all of its owners, not only for the country of the player who built it.
section: production#owners
see_also: [BuildConst, BaseUnit, ActsLike]
when_omitted:
  kind: value
  value: "no"
---

Before you turn this on, give each side a Construction Yard with only its own countries as owners. Otherwise every player can build the buildings of both sides, as long as they have the prerequisites.

A Construction Yard then also works for players if it isn't in [`BuildConst`](/keys/buildconst/).
