---
key: Side
scope: themes
label: Music tracks
summary: Only players of these sides get this track in their playlist.
section: music#playlist
see_also: [Normal, Scenario, RequiredAddon]
when_omitted:
  kind: value
  value: <none>
  note: All sides.
---

Enter the IDs from [`[Sides]`](/formats/rules-registries/#sides) in `rules.ini`, with commas between them, such as `Side=GDI,Nod`. Sides that are only in `firestrm.ini` or in a map are ignored here. If no valid side is left, the track isn't limited to a side.

To remove the limit of a track from `theme.ini` in `theme01.ini`, set `Side=<none>`. An empty `Side=` doesn't change it.
