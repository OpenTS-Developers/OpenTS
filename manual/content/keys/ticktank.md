---
key: TickTank
summary: Makes the building a deployed tick tank. Its vehicle turns east before it deploys.
section: deploying#special-types
see_also: [DeploysInto, UndeploysInto, DeployToFire]
when_omitted:
  kind: value
  value: "no"
---

When the AI attacks another vehicle, its tick tanks deploy before they fire, if their cell is flat and allows buildings. They attack infantry and buildings without deploying, so the vehicle needs a weapon too.

With [`DeployToFire=yes`](/keys/deploytofire/) on the vehicle, it deploys for every target instead, even for players.
