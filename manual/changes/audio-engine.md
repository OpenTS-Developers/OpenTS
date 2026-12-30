---
title: A new audio engine replaces DirectSound and plays more sounds at the same time
category: internal
release: 0.2.0
targets: []
credit: [ZivDero, CCHyper]
---

Sound effects, music and EVA now play through the audio engine of OpenTS, which uses the miniaudio library, instead of DirectSound. By default, up to 16 sound effects can play [at the same time](/keys/channels/). Before, it was five.

If the player switches to headphones or another output device, the sound now continues there. Before, the game went silent.

CCHyper wrote the audio system of Vinifera, which was the first to use miniaudio for the game. The volume curve and the timing of movies come from there.
