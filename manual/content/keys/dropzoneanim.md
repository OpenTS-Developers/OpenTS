---
key: DropZoneAnim
summary: The animation of the flare that marks a drop zone.
section: trigger-springing#drop-zone-flares
see_also: [DropZoneRadius, "system:map-visibility"]
when_omitted:
  kind: value
  value: none
---

:::danger
Always set an animation if a map uses the action [Drop Zone Flare (waypoint)...](/mapping/actions/taction-dz/). Without one, the game crashes when the trigger fires.
:::

Use an AnimType that nothing else uses. All animations of this type reveal the map around them and disappear under buildings, even those that don't come from the action.

[`LoopCount`](/keys/loopcount/) and [`Rate`](/keys/rate/#scope-animtype) of the animation in `art.ini` determine how long the flare is visible. Choose one without a sound, craters, scorch marks or fires, unless you want them at the drop zone.
