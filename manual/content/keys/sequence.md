---
key: Sequence
summary: The section in art.ini that lists the animations of an infantry type and their frames.
section: unit-artwork#infantry
see_also: ["FireUp", "FireProne", "Crawls", "JumpJet", "Crew"]
when_omitted:
  kind: value
  value: none
---

Without a `Sequence`, the infantry always shows the first frame of its SHP.

These are the names of the animations:

| Name | When it plays |
| --- | --- |
| `Ready` | Standing. Only the first frame of each facing is shown |
| `Walk` | Walking |
| `FireUp` | Firing while standing |
| `Down`, `Up` | Lying down and getting up |
| `Prone`, `Crawl` | Lying, and moving while lying down |
| `FireProne` | Firing while lying down |
| `Idle1`, `Idle2` | [Idle actions](/systems/capture/#idle-actions) |
| `Die1`, `Die2` | Killed by a warhead with [`InfDeath=1`](/keys/infdeath/) or `InfDeath=2` |
| `Die5` | Only for [`Doggie=yes`](/keys/doggie/), killed by a warhead with `InfDeath=4` or `InfDeath=5` |
| `Hover`, `Fly` | [Jumpjet](/systems/locomotors/#jumpjets) in the air: `Hover` when it moves slowly or not at all, `Fly` when it is fast |
| `FireFly` | Jumpjet that fires in the air |
| `Struggle` | Caught in a [web](/keys/webby/) |

The original files also have `Guard`, `Die3`, `Die4` and `Tumble`. They are never played, so you can leave them out.

An animation that is missing or has `0` frames doesn't play. Without `Walk`, the infantry slides over the ground. Without `Down`, it doesn't lie down when it is hit.

:::caution
Always set `Die1` and `Die2`, and `Die5` for infantry with `Doggie=yes`. Otherwise, the infantry can survive a hit that should kill it, with 1 health left.
:::

`Walk` and `Struggle` show each frame for 3 game frames. The animations for firing, crawling and dying show each frame for 1 game frame. You can't change this.

The direction at the end of a line is `N`, `NE`, `E`, `SE`, `S`, `SW`, `W` or `NW`, in capitals. These are directions on the map, so `N` is up and to the right on the screen. Without one, infantry that turns during an animation jumps back to its old direction afterward.
