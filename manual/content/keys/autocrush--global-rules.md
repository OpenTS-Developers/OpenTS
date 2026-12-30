---
key: AutoCrush
scope: global-rules
label: AI players
summary: The minimum IQ at which the AI lets its vehicles drive over attackers instead of firing back.
section: base-attacked#iq
see_also: ["IQ", "Crusher"]
when_omitted:
  kind: value
  value: "2"
---

The attacker has to be within the distance in [`Crush`](/keys/crush/), and vehicles in a team don't do this. The [easy AI](/systems/difficulty/) normally never does it, regardless of its `IQ`.

When AI vehicles attack something within this distance that they can crush, they normally drive over it regardless of the `IQ`.
