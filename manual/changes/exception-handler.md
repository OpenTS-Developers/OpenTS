---
title: Add a report and a minidump for each crash, in the Exceptions folder
category: feature
release: 0.1.0
breaking: true
targets:
- type: command
  id: launch:no-exception-trap
  effect: removed
- type: command
  id: launch:exception-test
  effect: added
credit: [ZivDero]
---

After a crash, there is now a new folder in `Exceptions` next to `Game.exe`, with a minidump, a report as text and the end of the debug log. This also works for crashes during the start, in other threads, and for errors that the game reports itself. Attach the whole folder when you [report a crash](/using/crash-reports/).

The launch option `-XE` is removed, so delete it from your shortcuts. If a debugger is attached, it always gets the crash first. [`-EXCEPTIONTEST`](/using/command-line/#exception-test) is new and crashes the game on purpose, in the way that you choose, to test the reports.
