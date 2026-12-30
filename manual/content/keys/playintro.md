---
key: PlayIntro
summary: Plays the intro movie EVA.VQA the next time the game starts.
section: game-options#movies
when_omitted:
  kind: value
  value: "yes"
---

The game sets it to `no` before it plays the movie, so players only see it once. The other movies at the start don't depend on it.

[`FROMINSTALL`](/using/command-line/#from-install) on the command line plays the movie even with `no`. If a client starts a mission or match directly, the movie isn't played, and the setting doesn't change.
