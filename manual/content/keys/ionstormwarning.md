---
key: IonStormWarning
summary: Length of the warning before an ion storm, in seconds at 15 fps.
section: ion-storms#starting-and-stopping
when_omitted:
  kind: value
  value: "31"
---

With `0`, there is no warning.

EVA announces the storm 15 seconds before it starts, 30 seconds before, and so on, but not at the very beginning of the warning. So `31` gives two announcements, `30` only one, and `15` or less none.
