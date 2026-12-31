---
title: Fix the order of the sides in LAN and internet games
category: fix
release: 0.2.0
targets: []
credit: [ZivDero]
---

In LAN and internet games, the sides now appear in the order listed in [`[Sides]`](/formats/rules-registries/#sides) in `rules.ini`, as they already did in skirmish and in games started by a client. Before, they appeared in the order in which they were first named in the country sections. This only made a difference if the countries in `[Houses]` weren't in the same order as their sides.
