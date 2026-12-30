---
key: SkipScore
summary: Skips the score screen after the player wins a mission, or after a skirmish or multiplayer match.
section: mission-settings#mission-end
see_also: [PostScore, EndOfGame, OneTimeOnly]
when_omitted:
  kind: value
  value: "no"
---

In missions, the movies [`PostScore`](/keys/postscore/) and [`PreMapSelect`](/keys/premapselect/) still play.

In skirmish and multiplayer, [`Win`](/keys/win/) and [`Lose`](/keys/lose/) still play too. To skip the score screen on every map, clients can use `SkipScoreScreen` in the [launch file](/formats/spawn-ini/#display).
