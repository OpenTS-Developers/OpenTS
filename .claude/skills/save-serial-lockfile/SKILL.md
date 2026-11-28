---
name: save-serial-lockfile
description: Use when an OpenTS change touches a save or checksum function (a Serialize function, a function taking SaveStreamClass, Compute_CRC, Compute_Game_CRC, Object_CRCs, Add_CRC, Put_All, Get_All, or the SERIALIZE_BIT macro), when a change alters the save layout or what the simulation computes, when tests/saveserial/functions.txt may be stale, or when the saveserial test fails. Classifies the change, sets GameVersionSerial, runs the harness, verifies that only intended hashes changed, and replaces functions.txt.
---

Read `.agents/skills/save-serial-lockfile/SKILL.md` at the repository root and follow it.
