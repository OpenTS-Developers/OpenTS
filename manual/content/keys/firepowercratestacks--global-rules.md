---
key: FirepowerCrateStacks
scope: global-rules
label: Global setting
summary: Allows a unit or building to get the bonus of several firepower crates.
section: crates#armor-speed-and-firepower
see_also: [FirepowerCrateStacksAdditively, ArmorCrateStacks]
when_omitted:
  kind: value
  value: "no"
---

There is no limit to the bonus.

With `no`, a unit that already has a firepower bonus gets money from a firepower crate in skirmish and multiplayer. Then the units nearby don't get the bonus either. A unit without a [`Primary`](/keys/primary/) weapon gets money with `yes` too.
