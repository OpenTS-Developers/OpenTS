---
title: Allow sounds to have several samples, loops and other settings from Yuri's Revenge
category: feature
release: 0.2.0
breaking: true
migration:
- Replace each `Volume` above `1` in the sections of `sound.ini` with the percentage that you want. Use `Volume=100` for full volume. Values above `1` no longer make a sound louder than its file.
targets:
- type: format
  id: sound-ini
  effect: changed
- type: key
  id: Volume
  effect: changed
  scope: sounds
- type: key
  id: Priority
  effect: changed
- type: key
  id: Range
  effect: added
  scope: sounds
- type: key
  id: Type
  effect: added
  scope: sounds
- type: key
  id: Sounds
  effect: added
- type: key
  id: MinVolume
  effect: added
- type: key
  id: Limit
  effect: added
- type: key
  id: Loop
  effect: added
- type: key
  id: LoopLimit
  effect: added
- type: key
  id: Delay
  effect: added
- type: key
  id: FShift
  effect: added
- type: key
  id: VShift
  effect: added
- type: key
  id: Control
  effect: added
- type: key
  id: Attack
  effect: added
- type: key
  id: Decay
  effect: added
- type: key
  id: Channels
  effect: added
credit: [ZivDero, CCHyper]
---

In [`sound.ini`](/formats/sound-ini/), a sound can now have [several samples](/systems/sound-effects/#several-samples) in [`Sounds`](/keys/sounds/), which are played at random or in order. It can [loop](/systems/sound-effects/#loops), with a pause between the repeats, and have separate samples for its [beginning and end](/systems/sound-effects/#attack-and-decay). Its pitch and volume can change at random. You can also limit how many copies play at once, and set [how far away](/systems/sound-effects/#distance) it can be heard.

`[Defaults]` contains the values for sounds that don't set them, and [`Channels`](/keys/channels/) in `[General]` sets how many sound effects can play at the same time.

[`Priority`](/keys/priority/#scope-sounds) now also accepts the words from Yuri's Revenge, such as `HIGH`, and a [`Volume`](/keys/volume/#scope-sounds) above `1` is a percentage. So sections that were written for Yuri's Revenge sound as intended. The original files don't set any `Volume`, so their sounds don't change.

CCHyper is credited for the additions in Vinifera that this is based on: `SEQUENTIAL` and `QUEUE` in [`Control`](/keys/control/), and `SHROUDED` and `UNSHROUDED` in [`Type`](/keys/type/#scope-sounds).
