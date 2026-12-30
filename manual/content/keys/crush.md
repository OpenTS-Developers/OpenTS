---
key: Crush
summary: How close a crushable target has to be before an AI vehicle tries to drive over it, in cells.
section: movement-and-terrain#crushing
see_also: ["Crusher", "Crushable", "PlayerAutoCrush", "AutoCrush", "system:difficulty"]
when_omitted:
  kind: value
  value: "1.5"
---

With `0`, AI vehicles don't drive at targets to crush them.

A vehicle that is attacked by something crushable within this distance also drives at the attacker, if all of these are true:

- The vehicle isn't in a team.
- The IQ of the AI is at least [`AutoCrush`](/keys/autocrush/#scope-global-rules) in `[IQ]`.
- The AI doesn't use the settings in `[Difficult]`. See [Difficulty](/systems/difficulty/).
- The attacker doesn't have [`Disguised=yes`](/keys/disguised/).
