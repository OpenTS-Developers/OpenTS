---
command_id: launch:desync-test
---

This only works in matches over the network and in [replays](/using/command-line/#replay). In a match, one player with the option is enough, and it works once each time the game is started.

In a replay, every number from `1` works. In a match, use `-DESYNCTEST=2520`. Many other numbers have no effect, because the game only compares the players' states on some frames. If this frame has no effect either, check the [other conditions](/using/out-of-sync-reports/#testing).
