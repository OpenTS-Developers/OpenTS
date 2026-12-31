---
key: Trainable
summary: Whether a unit or building gets experience for its kills and can be promoted by veteran crates.
section: veterancy#promotion
when_omitted:
  kind: context-dependent
  note: "`yes` for units, `no` for buildings."
---

Other ways to [promote](/systems/veterancy/#promotion-without-kills) it work even with `no`, such as an armory or a trigger.

For a vehicle that [deploys](/systems/deploying/) into a building and fights there, set `Trainable=yes` on the building too. Otherwise it gets no experience for its kills while it is deployed.
