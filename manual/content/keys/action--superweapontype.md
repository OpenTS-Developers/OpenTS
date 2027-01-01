---
key: Action
scope: superweapontype
label: Superweapons
summary: The cursor for choosing the superweapon's target. With None, the superweapon is used as soon as the player clicks its cameo.
section: superweapons#new-superweapons
when_omitted:
  kind: value
  value: "None"
---

Use one of the actions that are [free for superweapons](/reference/enums/cursor-action/). With the action of a normal order, such as `Move` or `Attack`, the player's next order of this type also fires the superweapon when it is ready.

`None` is only for superweapons without a target: `Type=HunterSeeker` and `Type=Firestorm`. With all others, the charge is lost, because they are fired at a corner outside the playable area. A misspelled action has the same result.

If several superweapons have the same action, only the first of them in `[SuperWeaponTypes]` can be used. This doesn't apply to `None`.

`Type=EMPulse` needs `Action=EMPulse`.

:::danger
If you have superweapons with `Type=MultiMissile`, one of them needs `Action=Nuke`. Otherwise, the game can crash when a unit collects a [missile crate](/systems/crates/#contents).
:::
