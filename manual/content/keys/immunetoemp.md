---
key: ImmuneToEMP
summary: Makes the unit or building immune to EMPs.
section: emp-pulse#affected-units
see_also: ["IsCoreDefender", "EMEffect", "Cyborg"]
when_omitted:
  kind: context-dependent
  note: "`yes` for vehicles and buildings with [`IsCoreDefender=yes`](/keys/iscoredefender/), otherwise `no`."
---

Aircraft with `ImmuneToEMP=yes` don't crash either. The setting doesn't protect against [ion storms](/systems/ion-storms/).
