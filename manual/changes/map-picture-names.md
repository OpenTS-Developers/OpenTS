---
title: Map captures are now called map pictures
category: feature
release: 0.3.0
targets:
- type: command
  id: launch:picture
  effect: added
- type: command
  id: launch:picture-map
  effect: added
- type: command
  id: launch:picture-output
  effect: added
- type: format
  id: picture-ini
  effect: added
- type: command
  id: launch:capture
  effect: removed
- type: command
  id: launch:capture-map
  effect: removed
- type: command
  id: launch:capture-output
  effect: removed
- type: format
  id: capture-ini
  effect: removed
breaking: true
migration:
- "In scripts that draw maps, replace `-CAPTURE`, `-CAPTUREMAP` and `-CAPTUREOUT` with `-PICTURE`, `-PICTUREMAP` and `-PICTUREOUT`. With the old options, the game opens its window and shows the menu."
- "In the settings files, rename the section `[Capture]` to `[Picture]`. Otherwise, the game exits with an error and draws no picture."
credit: [ZivDero]
---

The command line options that draw a map as a PNG file have new names. `-PICTURE`, `-PICTUREMAP` and `-PICTUREOUT` replace `-CAPTURE`, `-CAPTUREMAP` and `-CAPTUREOUT`. In the [settings file](/formats/picture-ini/), the section `[Capture]` is now called `[Picture]`. The old names no longer work.
