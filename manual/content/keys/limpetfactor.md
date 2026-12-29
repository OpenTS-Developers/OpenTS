---
key: LimpetFactor
summary: How much of its speed a vehicle loses when this warhead attaches a limpet to it, in percent.
section: deploying#limpet-drones
see_also: [ROT]
when_omitted:
  kind: value
  value: "0"
---

Set a whole number from `0` to `100`, without a percent sign: `50%` works like `0`. With `100`, the vehicle can't move anymore, and slow vehicles already stop at lower values. Don't use values above `100`. With `0`, the weapon fires normal shots. With any other value, a unit or building that attaches a limpet with it is used up.

Infantry, aircraft and buildings can get a limpet too, but only vehicles become slower. The player who attached it sees what the target sees as soon as it moves, except with aircraft.

Each player can attach one limpet to a target. If several players do, the newest one determines the speed.

A [service depot](/systems/repair/#service-depots) or a [healing weapon](/systems/repair/#healing-weapons) removes all limpets from a unit. Self-healing and deploying don't.

A limpet also triggers the event [Limped](/mapping/events/tevent-limped/).
