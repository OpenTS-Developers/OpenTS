---
command_id: launch:verify-replay
---

With this option, a script can check whether a change to the game or the rules affects old replays. The exit code is `0` if the replay plays out as it was recorded, and otherwise `1`. The reason is then in the Command Prompt and in the [debug log](/using/debug-logging/). A relative path starts at the game's folder.

[Launch request](/formats/launch-request/#verify) explains what is compared. A request can also save the new recording and return the first frame that is different.
