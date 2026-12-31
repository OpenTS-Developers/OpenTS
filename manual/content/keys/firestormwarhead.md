---
key: FirestormWarhead
summary: Warhead that an active firestorm wall uses to destroy units.
section: laser-fences#units
see_also: [FirestormWall, C4Warhead]
when_omitted:
  kind: value
  value: none
---

Its [`InfDeath`](/keys/infdeath/) normally determines how infantry dies. The damage always destroys the unit, regardless of [`Verses`](/keys/verses/).

Don't use this warhead for weapons or as the [`C4Warhead`](/keys/c4warhead/). Vehicles and aircraft that it destroys normally explode with the [`DefaultFirestormExplosionSystem`](/keys/defaultfirestormexplosionsystem/) instead of their [`Explosion`](/keys/explosion/), even if there is no firestorm wall.
