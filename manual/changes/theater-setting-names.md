---
title: Rename MMSuffix, ImageLetter, LowRadarBrightness and HighRadarBrightness
category: feature
release: 0.3.0
targets:
- type: key
  id: MMSuffix
  effect: removed
- type: key
  id: MM
  effect: added
- type: key
  id: ImageLetter
  effect: removed
- type: key
  id: Char
  effect: added
- type: key
  id: LowRadarBrightness
  effect: removed
- type: key
  id: BrightnessStart
  effect: added
- type: key
  id: HighRadarBrightness
  effect: removed
- type: key
  id: BrightnessEnd
  effect: added
breaking: true
migration:
- Rename `MMSuffix` to `MM` in the theater sections of `rules.ini` and `firestrm.ini`.
- Rename `ImageLetter` to `Char` in the theater sections of `rules.ini` and `firestrm.ini`.
- Rename `LowRadarBrightness` to `BrightnessStart` in the theater sections of `rules.ini` and `firestrm.ini`.
- Rename `HighRadarBrightness` to `BrightnessEnd` in the theater sections of `rules.ini` and `firestrm.ini`.
credit:
- ZivDero
---

These settings of [theaters](/systems/theaters/#new-theaters) have new names. The old names no longer have an effect:

| Old name | New name |
| --- | --- |
| `MMSuffix` | [`MM`](/keys/mm/) |
| `ImageLetter` | [`Char`](/keys/char/) |
| `LowRadarBrightness` | [`BrightnessStart`](/keys/brightnessstart/) |
| `HighRadarBrightness` | [`BrightnessEnd`](/keys/brightnessend/) |
