---
title: The source code no longer detects MMX and CMOV
category: internal
release: 0.2.0
breaking: true
targets: []
credit: [tinix0]
---

The detection of MMX and CMOV and its flags have been removed from the source code. The functions that used them are now written in C++. `Get_CPU_Type` still returns the family and vendor of the processor, but no longer has an argument for the MMX flag.
