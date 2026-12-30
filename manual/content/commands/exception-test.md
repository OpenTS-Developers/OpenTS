---
command_id: launch:exception-test
---

To see what a [crash report](/using/crash-reports/) looks like, use `-EXCEPTIONTEST=av-write`. The other values are for programmers who want to test certain types of crashes:

| Value | Crash |
| --- | --- |
| `av-read` | Reads from an invalid address |
| `av-write` | Writes to an invalid address |
| `stack` | Stack overflow |
| `purecall` | Call of a pure virtual function |
| `terminate` | Call of `std::terminate` |
| `invalidparam` | Invalid parameter for a function of the C library |
| `fatal` | Error that the game reports itself, with the text `Requested test failure 1.` |
| `worker` | Writes to an invalid address in a second thread |
| `sectionfault` | Like `av-write`, with a second crash while the report is written |
| `wndproc` | Writes to an invalid address while the window handles a message |
| `timer` | Writes to an invalid address in the thread of a timer |

Most of them crash the game right at the start, before its window opens. `wndproc` crashes as soon as there is a window, and `timer` 200 milliseconds later. With any other value, the game starts normally.
