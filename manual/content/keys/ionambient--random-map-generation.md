---
key: IonAmbient
scope: random-map-generation
label: Random maps
summary: How bright the map is during an ion storm. 1 is normal daylight, and lower values are darker.
section: map-generation#ion-storms
see_also: [UseIonStorms]
when_omitted:
  kind: context-dependent
  note: The brightness for the `Time` of the map, without the reduction for tundra and taiga.
---

The value isn't relative to the time of day. If it is higher than the brightness of a night map, that map gets brighter during the storm.
