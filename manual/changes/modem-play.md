---
title: Games over a modem or null-modem cable are removed
category: feature
release: 0.1.0
breaking: true
targets:
- type: command
  id: fixed:cancel-modem-operation
  effect: removed
- type: key
  id: ModemName
  effect: removed
- type: key
  id: Port
  effect: removed
- type: key
  id: IRQ
  effect: removed
- type: key
  id: Baud
  effect: removed
- type: key
  id: Compression
  effect: removed
- type: key
  id: ErrorCorrection
  effect: removed
- type: key
  id: DialMethod
  effect: removed
- type: key
  id: InitStringIndex
  effect: removed
- type: key
  id: CallWaitStringIndex
  effect: removed
- type: key
  id: CallWaitString
  effect: removed
- type: key
  id: PhoneIndex
  effect: removed
credit: [ZivDero]
---

Their menus and the phone book are gone too, and their settings in `sun.ini` are ignored. Use a LAN game instead.
