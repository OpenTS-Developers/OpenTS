---
key: Side
scope: housetype
label: Countries
summary: The side that this country belongs to. Only needed if the Sides section doesn't list the country.
section: countries#new-countries
see_also: [Multiplay, Crew, Technician, ActsLike]
when_omitted:
  kind: inherited
  note: The side whose entry in `[Sides]` lists this country, or none.
---

If [`[Sides]`](/formats/rules-registries/#sides) lists the country, `Side` has no effect. To move the country to another side, change `[Sides]`.

Assign every country that players can choose to a side. Without one, it uses the sidebar and EVA of the first side, but has no [hunter-seeker](/systems/superweapons/#hunter-seekers).
