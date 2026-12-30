---
key: ChargingVoice
summary: What EVA says when the superweapon starts to charge.
section: superweapons#cameo-and-eva
see_also: [RechargeVoice, ImpatientVoice, SuspendVoice]
when_omitted:
  kind: value
  value: none
---

EVA normally says it when a building gives the superweapon to the player, and again after each use. With [`UseChargeDrain=yes`](/keys/usechargedrain/), EVA doesn't say it after a use. With [`ManualControl=yes`](/keys/manualcontrol/), EVA only says it when the veins start the charge.

There is no message when a trigger or crate gives the superweapon, or when it continues to charge after low power.

Enter a name from the [list of EVA messages](/reference/enums/eva-messages/), such as `00-I000`. With any other name, EVA says nothing. For a message of your own, [replace the file](/systems/eva-speech/#replacing-messages) of one from the list.
