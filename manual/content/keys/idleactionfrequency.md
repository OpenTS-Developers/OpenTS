---
key: IdleActionFrequency
summary: How long infantry waits between two idle actions, in minutes at 15 fps.
section: capture#idle-actions
see_also: [VoiceComment, Sequence, Fraidycat]
when_omitted:
  kind: value
  value: ".083"
---

With `0`, infantry plays idle actions nearly all the time. No value turns them off completely, but with `1000` they are very rare.

Idle actions also can't happen more often than the [`Rate`](/keys/rate/#scope-mission-behavior) of the mission allows, so values far below the `Rate` in `[Guard]` make little difference.
