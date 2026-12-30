---
title: Fix flattened movies on wide screens, and leftovers around the menu movies
category: fix
release: 0.2.0
targets:
- type: key
  id: StretchMovies
  effect: changed
credit: [ZivDero, CCHyper]
---

With [`StretchMovies=yes`](/keys/stretchmovies/), full-screen movies looked flattened on every screen that is wider in proportion than the movie. Now they keep their proportions: a movie of 640 × 400 pixels is shown at 1728 × 1080 on a screen of 1920 × 1080, with black bars at the sides.

If the title movies of Tiberian Sun and Firestorm in the main menu don't fill the screen, the area around them is now black. Before, parts of the previous picture were visible there.

CCHyper is credited for the fix in Vinifera, which this one is based on.
