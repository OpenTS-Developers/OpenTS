---
key: Insignificant
scope: aircrafttype
label: Units and buildings
summary: Lets the owner of this unit or building be defeated while it still exists, and turns off some EVA messages about it.
section: leaving-a-match#defeat
see_also: ["system:capture", "system:destruction-and-debris"]
when_omitted:
  kind: context-dependent
  note: "`no` for units and buildings."
---

`yes` has more effects on units and buildings:

- The AI doesn't send units to defend them.
- A positive [`BuildLimit`](/keys/buildlimit/) only limits how many of them are in production at the same time, not how many a player can own.
- Most trigger events that check what a house still has, such as [Destroyed, All...](/mapping/events/tevent-all-destroyed/), ignore them.

Some effects are different for units and buildings:

- **Units:** EVA doesn't say "Unit lost" when one is destroyed. Attacks on harvesters are still announced.
- **Buildings:** EVA doesn't announce attacks on them, and there is no radar event. If one is destroyed, it doesn't count as a loss or a kill on the [score screen](/systems/leaving-a-match/#score-screen), but the attacker still gets the points.

If a player only has buildings with `Insignificant=yes`, they can't use Sell Mode, Repair Mode or Power Mode.

Don't set it on refineries, landing pads or service depots. Harvesters and aircraft don't find them automatically then, and neither do vehicles on the `Repair` mission.
