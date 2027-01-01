---
key: IRepairStep
summary: Health that infantry regains with each step in a hospital.
section: repair#hospitals
when_omitted:
  kind: value
  value: "1"
---

`0` and negative numbers work like `1`.

Infantry that heals on Tiberium ([`TiberiumHeal=yes`](/keys/tiberiumheal/#scope-aircrafttype)) also regains this much per step. For vehicles and aircraft, set [`RepairStep`](/keys/repairstep/).
