---
title: Debug logs are now written to the user directory if one is set
category: feature
release: 0.3.0
targets:
- type: command
  id: launch:user-directory
  effect: changed
credit: [DaliborFox]
---

With [`-USERDIR`](/using/command-line/#user-directory), [debug logs](/using/debug-logging/) and [out-of-sync reports](/using/out-of-sync-reports/) are now in the folder `Debug` of the user directory instead of next to the program. Without the option, they are still next to the program.
