---
key: Delay
scope: sounds
label: Sounds
summary: Pause between two repeats of a looping sound, in milliseconds.
section: sound-effects#loops
see_also: [Loop, Control]
when_omitted:
  kind: value
  value: "0"
---

It only works with `LOOP` or `PREDELAY` in [`Control`](/keys/control/).

With two numbers, each pause has a random length between them: `Delay=500 1500` is half a second to one and a half seconds. The game speed doesn't change it.

If one of the numbers has a decimal point, both are in seconds. So `Delay=0.5 1.5` is the same, but `Delay=500 1.5` is 1.5 to 500 seconds.

After each pause, the loop only continues if [`Limit`](/keys/limit/) and [`Channels`](/keys/channels/) allow it. Otherwise it ends early, even with [`Loop=0`](/keys/loop/). A higher [`Priority`](/keys/priority/#scope-sounds) helps when all channels are in use.
