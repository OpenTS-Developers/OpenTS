---
title: Fix all maps using the random terrain pattern of the first one
category: fix
release: 0.2.0
targets: []
credit: [ZivDero]
---

Some terrain tiles, such as clear ground, have variations that the game chooses at random. It only did this for the first map after the start of the program, and all later maps had the same pattern. Other random details of their look were also different from those after a fresh start. Now every map gets its own pattern, and looks as if it were the first one.
