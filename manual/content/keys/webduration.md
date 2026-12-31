---
key: WebDuration
summary: How long infantry is caught in a web, in frames.
section: warheads#webs
see_also: [Webby, WebDurationVariation, IsWebImmune]
when_omitted:
  kind: value
  value: "300"
---

A second web only keeps infantry trapped longer if its duration exceeds the time left on the first web.

A unit with a web weapon doesn't choose caught infantry as a target by itself until about a quarter of `WebDuration` is left, not even for its other weapon.
