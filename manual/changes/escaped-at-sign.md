---
title: Allow an at sign in briefings and tooltips
category: feature
release: 0.2.0
targets:
- type: format
  id: ini-syntax
  effect: changed
credit:
- ZivDero
---

In tooltips and briefings and on the map selection screen, an `@` [starts a new line](/formats/ini-syntax/#line-breaks-in-text). To show an `@` there, write `\@`, and to show a backslash, write `\\`. All other texts look as before.
