---
key: Description
scope: aircrafttype
label: Units and buildings
summary: Text in the tooltip of the cameo, below the name and cost.
section: sidebar#cameos
see_also: [Cameo, SidebarCameoText]
when_omitted:
  kind: value
  value: ""
---

Long lines are wrapped automatically. [`@` starts a new line](/formats/ini-syntax/#line-breaks-in-text):

```ini title="rules.ini"
[SMECH]                 ; Wolverine
Description=Fast walker@Strong against infantry
```
