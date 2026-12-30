---
key: Cost
scope: difficulty-settings
label: Difficulty levels
summary: Cost multiplier for everything that players and AI with this difficulty level build.
section: difficulty#multipliers
when_omitted:
  kind: value
  value: "1"
  note: "This is a [resetting key](/formats/ini-syntax/#resetting-keys). Repeat it in every rules file or map that has the section of the difficulty level, or it is reset to `1`."
---

Don't set it so low that a base defense costs less than 1 credit, or the game can crash when the AI chooses a base defense.

The build time and the cost of repairs don't change with it. For the build time, use [`BuildTime`](/keys/buildtime/#scope-difficulty-settings). The [refund](/systems/production/#selling) for selling does change, unless the unit or building has a fixed one in [`Soylent`](/keys/soylent/).
