---
key: HunterSeeker
scope: aircrafttype
label: Units
summary: Makes a unit with the locomotor of aircraft a hunter-seeker, which flies to a random enemy and explodes there.
section: superweapons#hunter-seeker-vehicles
see_also: ["system:ion-storms"]
when_omitted:
  kind: value
  value: "no"
---

It doesn't have to come from the superweapon: one that is built in a factory or placed on a map also looks for a target immediately.

The unit needs a [`Primary`](/keys/primary/) weapon, or the game can crash when it reaches its target. It never fires its weapons normally. If it is elite and has an [`Elite`](/keys/elite/) weapon, it explodes with this one. With any other locomotor, it neither looks for targets nor explodes, and still can't fire.
