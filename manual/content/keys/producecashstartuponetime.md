---
key: ProduceCashStartupOneTime
summary: Pays the bonus for capturing the building only the first time.
section: produce-cash#capture
see_also: [ProduceCashStartup, Capturable, MultiplayPassive]
when_omitted:
  kind: value
  value: "no"
---

[`ProduceCashStartup`](/keys/producecashstartup/) is never paid for captures between players. With `no`, it is only paid again if the building goes back to a neutral owner, usually by a trigger, and is captured from that owner.
