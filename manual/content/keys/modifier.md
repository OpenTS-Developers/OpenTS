---
key: Modifier
summary: The share of a weapon's damage an armor class takes from a warhead that gives the class no value.
see_also: ["BaseArmor", "Verses"]
when_omitted:
  kind: value
  value: "100%"
---

`Modifier` in an armor class's section sets the damage the class takes from every warhead that does not give the class a value itself. It accepts a whole percentage or a plain fraction such as `0.5`.

```ini title="rules.ini"
[ArmorTypes]
0=plate

[plate]
Modifier=50% ; half damage from a warhead that does not mention plate

[MyShellWH] ; example WarheadType
Modifier.plate=25%
```

A class with a [`BaseArmor`](/keys/basearmor/) does not use its `Modifier`. It takes the missing value from the base instead.

The built-in classes accept the key too. `[heavy]` with `Modifier=70%` applies to every warhead that gives `heavy` no value.

## Modifier.\<armor\> on a warhead

In a warhead's section, `Modifier.` followed by a class name sets this warhead's value for that one class, as an entry of the `Verses` list does. Write the class name exactly as `[ArmorTypes]` registers it, including letter case, and the built-in names in lower case. A key with another spelling is not read.

When one file gives a class both a `Verses` entry and a `Modifier.` key, the key is used. A `Verses` entry in a later file, such as a map, replaces the value either of them set.
