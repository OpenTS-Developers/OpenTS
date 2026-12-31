---
key: CreditTicks
summary: "Two sounds for the money in the sidebar: one while it goes up, one while it goes down."
section: sound-effects#interface-sounds
when_omitted:
  kind: value
  value: ""
  note: The money counter changes silently.
---

```ini title="rules.ini"
[AudioVisual]
CreditTicks=CREDUP1,CREDDWN1
```

Don't write a space after the comma, or the second sound is missing. With only one sound, the money goes down silently, and `none` turns off both. A misspelled first sound is skipped, so the second one is used for money going up.

The sounds are played with every step of the counter, at half of their volume.
