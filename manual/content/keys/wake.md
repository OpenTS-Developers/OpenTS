---
key: Wake
summary: The ripple laid on the water by something moving across it, falling into it or sinking through it.
see_also: [SplashList, IceBreakingWeight, Locomotor, Sinks, Underwater]
when_omitted:
  kind: value
  value: none
---

```ini title="rules.ini"
[AudioVisual]
Wake=MYWAKE ; an AnimType registered in [Animations]
```

The animation plays in four situations.

**Movement.** An object whose [`Locomotor`](/keys/locomotor/) is Drive, Hover or Levitate lays one at its position every tenth frame while it moves over open water and is not on a bridge. A vehicle whose type sets [`Underwater=yes`](/keys/underwater/) lays none. With the key unset, it leaves no trail.

**Splashes.** Some of the splashes that [`SplashList`](/keys/splashlist/) plays also lay a wake beside them. That page lists which ones.

**Ice giving way.** When ice breaks open into water, each object lost with it gets one. A vehicle starts to sink unless its [movement zone](/reference/enums/movement-zone/) is `Amphibious`, `AmphibiousCrusher`, `AmphibiousDestroyer`, `Water` or `WaterBeach`, and an infantryman or aircraft is removed. A vehicle in one of those zones stays up and gets none. [`IceBreakingWeight`](/keys/icebreakingweight/) and [`Fire`](/keys/fire/) cover what breaks ice.

**Sinking ships.** A vehicle that [sinks after being destroyed on water](/keys/sinks/) lays one every fourth game frame until it is removed, at the water's surface and up to 170 leptons from it along each map axis. With the key unset, it lays none.

:::danger[Set Wake in any mod with water or breakable ice]
Only the movement trail and a sinking ship check that the key is set. With `Wake` unset, the game crashes the first time a splash or breaking ice lays one.
:::
