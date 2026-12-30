---
title: Allow another player to decide when the host leaves an out-of-sync match
category: fix
release: 0.3.0
targets:
- type: system
  id: reconnect-dialog
  effect: changed
- type: format
  id: spawn-ini
  effect: changed
- type: system
  id: network-packet-validation
  effect: changed
credit:
- ZivDero
---

If the host left while the [out-of-sync window](/systems/reconnect-dialog/#out-of-sync-games) was open, the others could only quit. Now the first remaining player in color order becomes the host, and can load a saved game or continue.

The player with [`Host=yes`](/formats/spawn-ini/#the-host) in `spawn.ini`, or `host` in a launch request, is now the host from the start of the match. Before, this was only so after a saved game had been loaded, and until then the first player in color order was the host.
