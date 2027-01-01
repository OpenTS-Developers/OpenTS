---
key: ActsLike
summary: Country whose buildings a house can build in a mission.
section: mission-settings#additional-houses
see_also: [Owner, HunterSeeker, MultiplayPassive, "system:production", "system:ai-base-building"]
when_omitted:
  kind: computed
  note: "The country of the house, or none for a country with [`MultiplayPassive=yes`](/keys/multiplaypassive/)."
---

Enter the name of a country, its number in `[Houses]` counted from `0`, or `<none>`. With `<none>`, the Construction Yards of the house can't build anything, unless the rules have [`MultiMCV=yes`](/keys/multimcv/).

`ActsLike` also determines:

- the [base defenses](/systems/ai-base-building/#base-defenses) and walls that the AI chooses
- which [AI triggers](/systems/ai-team-production/#conditions) the house can use, if they are only for one side
- the [survivors](/systems/destruction-and-debris/#survivor-types) of its vehicles, aircraft and buildings, and the [disguise](/systems/capture/#disguise) of its spies
- its [hunter-seeker](/systems/superweapons/#hunter-seekers)
- the vehicles that it can get from a [crate](/systems/crates/)

The [`Color`](/keys/color/#scope-house-per-scenario) and the sidebar don't change.

After somebody else captures a Construction Yard, it still offers the buildings of the house that built it.
