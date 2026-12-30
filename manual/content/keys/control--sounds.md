---
key: Control
scope: sounds
label: Sounds
summary: "How the samples are played: at random, in a loop, with a pause and so on."
section: [sound-effects#several-samples, sound-effects#loops]
see_also: [Sounds, Loop, Delay, Attack, Decay, Limit]
when_omitted:
  kind: value
  value: NORMAL
---

You can combine several of these words, with spaces between them, such as `Control=LOOP RANDOM`:

| Word | What it does |
| --- | --- |
| `RANDOM` | Plays a random sample each time. |
| `SEQUENTIAL` | Plays the next sample each time, then starts again from the first. All units with this sound share the same sequence of samples. |
| `ALL` | Plays all samples, one after another. |
| `LOOP` | Repeats the sound as often as [`Loop`](/keys/loop/) says. |
| `PREDELAY` | Starts with a pause, which is set with [`Delay`](/keys/delay/). |
| `ATTACK` | The first sample is only played at the beginning, even in a loop. |
| `DECAY` | The last sample is only played at the end, even in a loop. |
| `INTERRUPT` | When the [`Limit`](/keys/limit/) of the sound is reached, a new copy replaces an older one that is about as loud. Without this word, only a louder copy does. |
| `QUEUE` | If the sound can't be played immediately because of its `Limit` or because all [`Channels`](/keys/channels/) are in use, it waits for up to 2 seconds. This doesn't work together with `PREDELAY`, and doesn't help the repeats of a loop with a [`Delay`](/keys/delay/). |

Use only one of `RANDOM`, `SEQUENTIAL` and `ALL`. With `LOOP` and `RANDOM`, the sample is chosen once, and all repeats use the same one. With `LOOP` and `ALL`, each repeat plays all samples of the main part of the sound.

`PREDELAY` with a random `Delay` is useful for units that would otherwise all make the same sound at the same moment.

`INTERRUPT` is for weapons that fire quickly, so that the newest shot is heard.

With `QUEUE`, set [`Limit`](/keys/limit/) to `0` or a high number. The waiting copies count for the limit too, so some of them may never be played.
