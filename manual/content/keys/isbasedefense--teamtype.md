---
key: IsBaseDefense
scope: teamtype
label: Team types
summary: Makes this a defensive team, which the AI can call back when its base is attacked.
section: ai-team-production#defensive-teams
when_omitted:
  kind: value
  value: "no"
---

This doesn't tell the team to stay in the base. For that, use a script such as `11,10`, which lets the units guard the area.
