---
title: Add hotkeys for the next and the previous music track
category: feature
release: 0.2.0
targets:
- type: command
  id: PrevTheme
  effect: added
- type: command
  id: NextTheme
  effect: added
credit: [ZivDero, CCHyper]
---

The hotkeys [Music: Next Track](/commands/nexttheme/) and [Music: Previous Track](/commands/prevtheme/) play another track and show its name for about a second. After the last track comes the first one again. They skip tracks whose file is missing, tracks with [`Normal=no`](/keys/normal/), those for another side, and in a campaign those for a later mission. Neither has a default key.

CCHyper is credited for the Vinifera hotkeys that this follows.
