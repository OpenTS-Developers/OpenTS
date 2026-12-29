---
key: IsBaseDefense
scope: buildingtype
label: Buildings
summary: Lets the AI build this building as a base defense.
section: ai-base-building#base-defenses
when_omitted:
  kind: value
  value: "no"
---

The AI doesn't need [`AIBuildThis`](/keys/aibuildthis/) for its base defenses. With `AIBuildThis=yes`, it also plans the building once like any other.

The AI [rates the strength](/keys/maximumbasedefensevalue/) of a defense only by its `Primary` weapon. The projectile needs [`AA=yes`](/keys/aa/) to count against aircraft, and [`AG=yes`](/keys/ag/) to count against vehicles and infantry. `Secondary`, `Burst` and `Range` don't count. If the `Primary` does no damage, the AI never chooses the defense.

Don't set another base defense as its [`Prerequisite`](/keys/prerequisite/), or the AI won't choose it. Only the [wall towers](/keys/aiwalltowers/) of the side are fine. The [`Cost`](/keys/cost/) of the defense has to be above `0`, or the game can crash when the AI chooses a defense.

For players, the setting only moves the cameo to the other base defenses, unless you set [`SortCameoAsBaseDefense=no`](/keys/sortcameoasbasedefense/). The AI also uses it to rate the building as a [target for its ion cannon](/systems/superweapons/#ai-ion-cannon-targets).
