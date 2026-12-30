---
key: BaseDefenseDelay
summary: How long the AI waits before it sends more units against the same attacker, in minutes at 15 fps.
section: base-attacked#defending-the-base
see_also: [ComputerBaseDefenseResponse]
when_omitted:
  kind: value
  value: ".25"
---

The delay only starts when the `ThreatPosed` of the defenders is high enough. If the AI doesn't have enough units, or needs more than six, it can send more at the next hit.

During the delay, other AI players don't send units against this attacker either, and no more teams are [paused](/systems/base-attacked/#paused-teams) because of it.

With `0`, the AI can send more units at every hit.
