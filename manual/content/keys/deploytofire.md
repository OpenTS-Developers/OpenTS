---
key: DeployToFire
summary: Makes the vehicle deploy when it attacks, instead of firing itself.
section: deploying#deploying-to-fire
see_also: ["DeploysInto", "NoMovingFire", "Buildable"]
when_omitted:
  kind: value
  value: "no"
---

If the vehicle is on a slope or on land that doesn't allow buildings, it looks for a better cell nearby that is in range. If it finds none, it normally abandons the target.

A player's vehicle with this setting doesn't look for targets itself. It attacks when it is ordered to, and normally retaliates, but not if it deploys into a building with [`Artillary=yes`](/keys/artillary/). The AI's vehicles look for targets as usual.
