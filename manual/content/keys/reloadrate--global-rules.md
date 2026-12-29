---
key: ReloadRate
scope: global-rules
label: Global default
summary: Time that an aircraft without its own ReloadRate needs to reload one round on a landing pad, in minutes at 15 fps.
section: aircraft-operations#landing-pads
see_also: ["system:repair"]
when_omitted:
  kind: value
  value: ".05"
---

With `0`, aircraft reload one round every frame.
