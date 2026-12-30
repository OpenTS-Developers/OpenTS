---
key: Veinhole
summary: Lets units attack the veinhole monster when its veins damage them.
section: veins#returning-fire
see_also: ["VeinholeWarhead", "Retaliate"]
when_omitted:
  kind: value
  value: "no"
---

Only set it on the warhead in [`VeinholeWarhead`](/keys/veinholewarhead/). If a weapon uses the warhead, units can also return fire on allies that hit them, even on missions with [`Retaliate=no`](/keys/retaliate/).
