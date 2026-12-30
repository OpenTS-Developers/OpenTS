---
key: ComputerBaseDefenseResponse
summary: How strong the defenders the AI sends to protect its base are compared with the attacker.
section: base-attacked#defending-the-base
see_also: ["system:target-selection"]
when_omitted:
  kind: value
  value: "3"
---

A higher value sends more units, but never more than six for one hit. With `0`, the AI sends none, but its teams are still [paused](/systems/base-attacked/#paused-teams).
