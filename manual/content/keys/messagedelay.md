---
key: MessageDelay
summary: How long most messages at the top of the screen are visible, in units of 14.4 seconds.
section: chat#messages
when_omitted:
  kind: value
  value: ".6"
---

With `0`, messages disappear almost immediately.

`MessageDelay` also applies to the trigger action [Text Trigger](/mapping/actions/taction-text-trigger/) if the action's own time is `0` or negative. Ion storm warnings and the name of a new music track have a fixed time instead.
