---
title: Allow maps to contain their own texts for the Text Trigger action
category: feature
release: 0.2.0
targets:
- type: format
  id: tutorial-ini
  effect: added
- type: action
  id: TACTION_TEXT_TRIGGER
  effect: changed
- type: format
  id: save-games
  effect: changed
credit:
- ZivDero
- CCHyper
---

A map can now have its own [`[Tutorial]`](/formats/tutorial-ini/) section. Its texts are added to those in `tutorial.ini`, or replace the ones with the same number, but only in this mission. Its saved games contain them too.

Texts are no longer cut off after 299 characters. A line whose number isn't a whole number is now skipped, with a note in the debug log. Before, it was read as text `0`.

CCHyper wrote the Vinifera feature that this comes from.
