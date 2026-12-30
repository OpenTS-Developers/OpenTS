---
key: ForceFire
scope: warheadtype
label: Warheads
summary: "A yes or no for each armor type: with no, weapons with this warhead can't fire at targets with that armor, even when ordered to."
section: warheads#targets-by-armor-type
see_also: ["BaseArmor", "Verses"]
when_omitted:
  kind: context-dependent
  note: "If the armor type has a [`BaseArmor`](/keys/basearmor/), the value of the warhead for that one is used. Otherwise, the `ForceFire` in the section of the armor type counts, which is `yes` by default."
---

If a unit has another weapon that can be fired at the target, it uses that one. Otherwise, there is no attack cursor, and the unit doesn't choose such targets or fire back at them either.

The ground and walls can still be attacked, because `ForceFire` doesn't apply to them.

A shorter list only changes the armor types at the start of the order. Don't leave out a value in the middle, because empty entries don't count. For a single one, such as `ForceFire.heavy=no`, write the name with the same upper and lower case as in `[ArmorTypes]`, and the five original ones in lower case, or the line is ignored.

This line is used instead of the value in the list of the same file. A list in a later file replaces it if it is long enough.
