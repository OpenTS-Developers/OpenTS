---
command_id: launch:multiple-instances
---

Without this option, the game closes immediately if another copy is running. It is enough if one of the two copies uses it, but with more than two, use it for all of them.

Give each copy its own folder with [`-USERDIR`](/using/command-line/#user-directory), such as `-MULTIINSTANCE -USERDIR=Player2`. Otherwise, they use the same `sun.ini`, and each one overwrites the options that another one has saved.
