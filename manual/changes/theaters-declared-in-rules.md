---
title: Allow mods to add, replace and remove theaters
category: feature
release: 0.2.0
targets:
- type: format
  id: rules-registries
  effect: changed
- type: format
  id: theater-control
  effect: changed
- type: key
  id: Root
  effect: added
- type: key
  id: IsoRoot
  effect: added
- type: key
  id: Suffix
  scope: theater
  effect: added
- type: key
  id: MMSuffix
  effect: added
- type: key
  id: ImageLetter
  effect: added
- type: key
  id: IsArctic
  effect: added
- type: key
  id: IsIceGrowthEnabled
  effect: added
- type: key
  id: LowRadarBrightness
  effect: added
- type: key
  id: HighRadarBrightness
  effect: added
- type: key
  id: Theater
  scope: scenarios
  effect: changed
- type: key
  id: NewTheater
  effect: changed
credit: [ZivDero]
---

You can now list the [theaters](/systems/theaters/#new-theaters) of your mod in [`[Theaters]`](/formats/rules-registries/#theaters) of `rules.ini`. If Firestorm is installed, those from `firestrm.ini` are added after them. A list in either file replaces the original theaters `TEMPERATE` and `SNOW`, so enter them too if you want to keep them. Without a list, nothing changes.

Each theater has a section with its name in `rules.ini`. If Firestorm is installed, values in `firestrm.ini` replace those in `rules.ini`:

- [`Root`](/keys/root/), [`IsoRoot`](/keys/isoroot/), [`Suffix`](/keys/suffix/#scope-theater) and [`MMSuffix`](/keys/mmsuffix/) for the names of its files
- [`ImageLetter`](/keys/imageletter/) for artwork with [`NewTheater=yes`](/keys/newtheater/)
- [`IsArctic`](/keys/isarctic/) and [`IsIceGrowthEnabled`](/keys/isicegrowthenabled/) for snow and ice
- [`LowRadarBrightness`](/keys/lowradarbrightness/) and [`HighRadarBrightness`](/keys/highradarbrightness/) for the radar

For buildings and artwork with `NewTheater=yes`, the second letter of the file name is now replaced whenever it is the `ImageLetter` of any theater. Before, this only happened with names that start with `GA`, `NA`, `GT`, `NT`, `CA` or `CT`. The original artwork has the same names as before in a new game, but check other artwork of your mod with `T` or `A` as the second letter.

If the [`Theater`](/keys/theater/#scope-scenarios) of a map doesn't exist, the map now uses the first theater. Before, the game tried to load archives with random names.
