---
key: SpecialThreatValue
summary: How much units and buildings with a TargetSpecialThreatCoefficient prefer or avoid this target.
section: target-selection#target-preferences
when_omitted:
  kind: value
  value: "0"
---

It has no effect while the [`TargetSpecialThreatCoefficient`](/keys/targetspecialthreatcoefficient/) of the attacker is `0`. With a negative `SpecialThreatValue`, units that normally prefer such targets avoid this one, and the other way around.
