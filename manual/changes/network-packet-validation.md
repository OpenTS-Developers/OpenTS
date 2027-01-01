---
title: Fix invalid network packets affecting multiplayer matches
category: fix
release: 0.2.0
targets: []
credit:
- ZivDero
- Rampastring
---

The game now [checks](/systems/network-packet-validation/) all multiplayer packets and drops those that are malformed, too large, cut off, or don't come from the address of their player. This happens before they can change a connection or add a command. Before, the game read past the end of a packet that was shorter than its header. A frame report from an unknown address could also move the connection of the player that it named to this address.

Rampastring wrote the Vinifera fixes against manipulated network packets that this is based on.
