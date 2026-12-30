---
key: RechargeVoice
summary: What EVA says when the superweapon is ready.
section: superweapons#cameo-and-eva
see_also: [ChargingVoice, ImpatientVoice, SuspendVoice]
when_omitted:
  kind: value
  value: none
---

It isn't used for superweapons with [`UseChargeDrain=yes`](/keys/usechargedrain/), or when a trigger or crate gives one that is ready immediately.

Enter a name from the [list of EVA messages](/reference/enums/eva-messages/), such as `00-I000`. With any other name, EVA says nothing. For a message of your own, [replace the file](/systems/eva-speech/#replacing-messages) of one from the list.
