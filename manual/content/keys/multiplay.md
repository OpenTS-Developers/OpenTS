---
key: Multiplay
summary: Lets players choose this country in the menus for skirmish and LAN games.
section: countries#new-countries
see_also: [MultiplayPassive, Side, Color]
when_omitted:
  kind: value
  value: "no"
---

AI players from the menu get a random country with `Multiplay=yes`.

A [launch file](/formats/spawn-ini/) can also use countries with `Multiplay=no`, but their players are missing in the [diplomacy panel](/systems/chat/#diplomacy-panel).

Don't combine `yes` with [`MultiplayPassive=yes`](/keys/multiplaypassive/), or players with this country start without any units.
