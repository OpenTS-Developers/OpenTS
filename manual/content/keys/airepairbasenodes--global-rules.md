---
key: AIRepairBaseNodes
scope: global-rules
label: Automatic repair in campaigns
summary: Whether computer houses can automatically repair structures they build during a campaign.
see_also: ["system:repair", "system:ai-base-building"]
when_omitted:
  kind: value
  value: "no"
---

With `AIRepairBaseNodes=yes`, computer houses mark new structures for automatic repair when they build them during a campaign. This includes structures outside the house's [base plan](/systems/ai-base-building/). Repairs start only when the [usual repair conditions](/systems/repair/#when-the-computer-repairs) are met.

Structures already on the map keep the repair setting in their `[Structures]` entry. For structures placed by [Create Building At...](/mapping/actions/taction-create-building-at/), the key applies only when the action's force flag is `0`.

A computer house can still repair a construction yard it deploys from an MCV with `AIRepairBaseNodes=no`. The key has no effect outside campaigns or on human players.

```ini title="rules.ini"
[AI]
AIRepairBaseNodes=yes
```
