---
key: Annoyance
summary: Makes the team stop and gather when it is attacked.
section: ai-team-production#teams-under-attack
see_also: [Suicide, Stray, "system:base-attacked"]
when_omitted:
  kind: value
  value: "no"
---

Afterward, the team goes on with the same mission of its script. This can happen again and again, so the team can take a long time to get past enemies.

If it is already fighting an armed enemy, it gathers but doesn't turn on the new attacker.

With [`Suicide=yes`](/keys/suicide/#scope-teamtype), it has no effect.
