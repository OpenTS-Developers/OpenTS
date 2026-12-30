---
key: Engineer
scope: infantrytype
label: Infantry
summary: Makes infantry an engineer, which captures enemy buildings and repairs bridges and the buildings of its owner and allies.
section: capture#engineers
when_omitted:
  kind: value
  value: "no"
---

An engineer that has a weapon normally doesn't shoot at buildings. If it is ordered to attack an enemy building with [`Capturable=no`](/keys/capturable/), it walks in and is lost.
