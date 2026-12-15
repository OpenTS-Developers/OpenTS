---
key: AIRepairBaseNodes
scope: global-rules
label: Campaign computer repairs
summary: Whether a computer house in a campaign flags the structures it places for automatic repair.
see_also: ["system:repair", "system:ai-base-building"]
when_omitted:
  kind: value
  value: "no"
---

With `AIRepairBaseNodes=yes`, a computer house in a campaign flags for repair each structure it places during play, except a trigger action's forced placement. The computer's repair routine can then switch repair on for it under the conditions in [When the computer repairs](/systems/repair/#when-the-computer-repairs). At `no`, the default, those structures stay unflagged.

The flag applies to any structure a computer house places in the normal way, including one a trigger action places, not only the structures in its base plan. A structure the scenario loads keeps the flag from its map record. Outside a campaign, placing a computer house's structure already flags it, so the key changes nothing there. A human house's structures never need the flag.

```ini title="rules.ini"
[AI]
AIRepairBaseNodes=yes
```
