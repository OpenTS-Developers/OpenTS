---
title: Fix cheating with forbidden commands in network games
category: fix
release: 0.2.0
targets:
- type: system
  id: network-packet-validation
  effect: changed
- type: system
  id: base-adjacency
  effect: changed
credit:
- ZivDero
---

In a network game, many rules for commands were only checked on the computer of the player who gave a command. So a player with a modified program could:

- place buildings far away from the base or under the shroud
- place a finished vehicle on any cell
- build something without its prerequisites
- sell walls of other players, and buildings with `Unsellable=yes`
- launch a missile without a charged superweapon
- break fixed alliances
- remove any other player from the match
- change the special rules of the match for everyone
- place animations that do damage anywhere on the map

Now every computer [checks the commands](/systems/network-packet-validation/#rules-for-each-command) when they are executed and ignores those that aren't allowed. If an unmodified game can't send such a command, all players see a message with the name of the sender.

A player is now only removed from the match when more than half of the other players have reported that this player is gone.
