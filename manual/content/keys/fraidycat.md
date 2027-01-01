---
key: Fraidycat
summary: Makes infantry panic and run around when it is attacked.
section: capture#fear
see_also: [Fearless, Doggie, Ammo, Scatter]
when_omitted:
  kind: value
  value: "no"
---

Also set [`Crawls=no`](/keys/crawls/) in `art.ini`, or the infantry crawls slowly while it panics.

With limited [`Ammo`](/keys/ammo/), it also panics after it has fired its last round, and stops attacking. It reloads when it has stopped panicking.

AI infantry, such as civilians on a map, also walks around a little when nobody attacks it.

Don't combine it with [`Fearless=yes`](/keys/fearless/), or the infantry never stops panicking after the first attack.
