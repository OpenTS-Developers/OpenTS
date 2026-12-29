---
key: BuildDelay
summary: Does nothing. To change the build time of a difficulty level, set BuildTime instead.
no_effect: true
see_also: ["system:production"]
when_omitted:
  kind: value
  value: ".03"
  note: The difficulty block is re-read from fixed defaults whenever its section is present, so a later file that contains the section without this key sets it back to .03.
---

[`BuildTime`](/keys/buildtime/#scope-difficulty-settings) is in the same section.
