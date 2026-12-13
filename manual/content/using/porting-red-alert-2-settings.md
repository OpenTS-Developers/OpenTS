---
title: Porting Red Alert 2 settings
summary: The edits settings written for Red Alert 2 or Yuri's Revenge need before OpenTS reads them the way those games did.
category: compatibility-migration
source_files:
  - code/vocini.cpp
  - code/audio/audioevent.h
related:
  - type: using
    id: porting-vinifera-mods
  - type: format
    id: sound-ini
---

Some OpenTS features follow Red Alert 2 and Yuri's Revenge and read the same keys, so settings copied from those games into a Tiberian Sun mod mostly work unchanged. The tables below list the settings that need an edit, grouped by file. Each row links the page that gives the accepted values and defaults.

The tables list features that OpenTS implements differently from Red Alert 2 and Yuri's Revenge or will not implement. A setting from those games that OpenTS does not read has no row.

## SOUND.INI

These rows apply to sections copied from Yuri's Revenge's `SOUNDMD.INI` into `SOUND.INI` or `SOUND01.INI`.

| In the Yuri's Revenge file | Change for OpenTS |
| --- | --- |
| `Volume` or `MinVolume` above `0` and no higher than `1` | Divide it by 100: `Volume=1` becomes `Volume=0.01`. Yuri's Revenge reads every value as a percentage, while OpenTS reads a value of 1 or less as a fraction of full loudness. See [`Volume`](/keys/volume/#scope-sounds). |
| No `Volume`, `MinVolume`, `Priority`, `Range` or `Limit` in `[Defaults]` | Add each missing key to `[Defaults]` with Yuri's Revenge's default: `Volume=80`, `MinVolume=20`, `Priority=NORMAL`, `Range=10` and `Limit=5`. OpenTS defaults to full loudness, `0`, `10` (`LOW`), 28 cells and three copies. See [`[Defaults]`](/formats/sound-ini/#defaults). |
| `FShift` with one value, such as `FShift=-10` | Write the value twice, as in `FShift=-10 -10`. Yuri's Revenge shifts the pitch of every play by that value. OpenTS reads one value as a range from minus to plus that value and draws the shift at random. See [`FShift`](/keys/fshift/). |
