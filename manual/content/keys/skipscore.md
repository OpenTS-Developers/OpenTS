---
key: SkipScore
summary: Skips the score screen after the player wins a mission.
section: mission-settings#mission-end
see_also: [PostScore, EndOfGame, OneTimeOnly]
when_omitted:
  kind: value
  value: "no"
---

The movies [`PostScore`](/keys/postscore/) and [`PreMapSelect`](/keys/premapselect/) still play.

In skirmish and multiplayer, use `SkipScoreScreen` in the [launch file](/formats/spawn-ini/#display) instead.
