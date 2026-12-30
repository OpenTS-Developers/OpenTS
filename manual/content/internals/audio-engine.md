---
title: Audio engine
summary: Playing sounds, music and other audio from the C++ code, and the parts of the audio engine
category: architecture
source_files:
  - code/audio/audiodefs.hh
  - code/audio/audiohandle.h
  - code/audio/audioring.h
  - code/audio/audiolevel.cpp
  - code/audio/audiodecode.cpp
  - code/audio/audiosample.cpp
  - code/audio/audiomixer.cpp
  - code/audio/audiostream.cpp
  - code/audio/audiodevice.h
  - code/audio/audiodevice_ma.cpp
  - code/audio/audioevent.cpp
  - code/audio/audioengine.cpp
  - code/audio/audiomovie.cpp
  - code/vocini.cpp
  - code/voc.cpp
  - code/vox.cpp
  - code/theme.cpp
  - code/themeini.cpp
---

The audio engine in `code/audio/` plays all sounds, music, EVA and the sound of movies. Its only object is the global `AudioEngine` (`code/audio/audioengine.h`). Each sound that it plays has a handle, which can change or stop the sound later.

## Playing audio

| Audio | Function | Notes |
| --- | --- | --- |
| Sound effect without a place | `Sound_Effect(voc, volume, pan, &handle)` | `code/voc.h` |
| Sound effect on the map | `Sound_Effect(voc, coord, &handle)` | Its volume and pan change as the player scrolls |
| Loop on the map while something lasts | `Play_If_In_Range(voc, coord, &handle)` | Call it on every update. It stops the loop out of range and starts it again if it is endless. For other sounds, start them with `true` as the fourth argument |
| Sound that belongs to the map | `Static_Sound(voc, coord, type)` | Endless loops start again after loading a saved game |
| EVA | `Speak(voice)` | `code/vox.h`, lines wait for each other |
| Music | `Theme` | `code/theme.h` |
| Any audio file | `AudioEngine.Open_Stream(filename, group, volume, loop)` | Read in pieces, for long files |
| AUD in memory | `AudioEngine.Play_Sample(data, group, volume)` | `data` can be freed after the call |

The settings of sound effects, such as `Limit` and `Priority`, are in [`sound.ini`](/systems/sound-effects/). The handle of `Sound_Effect` is optional. If you pass the same handle again, a call for the same sound effect changes the sound already playing. A call for a different sound effect replaces it.

Volumes are from 0 to 1, and `pan` from -1 (left) to 1 (right) in the engine, but from -100 to 100 in `Sound_Effect`.

## Rules

- **Threads:** call `AudioEngine` and handles only from the game thread. Only `Focus_Loss` and `Focus_Restore` can be called from any thread.
- **Device thread:** code in `AudioMixerClass::Render_Callback` must not allocate memory, write to the debug log, open files or wait for a lock.
- **Feeder thread:** `Fill` of a stream and the callbacks of the movie player run there, so they must not use the state of the game. The buffers of a file and of a movie are filled for the first time on the thread that starts them.
- **Regular updates:** loops that wait for something, such as a menu or a loading screen, have to call `Call_Back()`. Without it, streams go on, but no new track starts, waiting EVA lines don't start, loops with a `Delay` don't repeat, and finished sounds may not make room for new ones.
- **Memory:** a sound can still use its data after `Stop`. Wait until the handle's `Is_Finished()` is `true` before freeing it. `!Is_Playing()` isn't enough. You can free the AUD data passed to `Play_Sample` as soon as the call returns.
- **Sound types:** each sound effect refers to its `AudioEventTypeClass`. Stop all sounds and wait for them, or call `AudioEngine.End()`, before `Free_Vocs()`.
- **Archives:** before deleting a MIX file, call `Stop_Stream` for all streams from it, even those that are fading out. `Stop_All_Streams` does it for all. `Prep_Speech_For_Side` is an example.
- **Simulation:** nothing in the simulation may depend on the audio engine. `code/audio` doesn't use the deterministic math functions, and players hear different sounds.
- **Random numbers:** use `Sim_Random_Pick` or `NonCriticalRandomNumber` for sounds. The random numbers of the simulation would make a network game go out of sync.
- **Saved games:** never save a handle. After loading, start the sound again.

## Threads

| Thread | Work |
| --- | --- |
| Game | Starts and changes sounds, and loads samples into the cache |
| Device | Mixes all voices, only in `AudioMixerClass::Render_Callback`. If another thread is mixing at the same moment, it outputs silence for this period |
| Feeder | Reads and decodes the files of streams, closes them, calls the callbacks of the movie player, and restarts a lost device |

## Startup and shutdown

`AudioEngine.Init()` runs once when the window exists, but not in a run without a window. If it can't open a device, the game has no sound until it is restarted. If this fails, the debug log has one of these lines:

- `Audio: no output device, sound disabled`
- `Audio: mixer init failed`
- `Audio: event pool init failed`

If it works, the log has a line such as `Audio: Speakers (Realtek Audio), 48000 Hz, 3 x 480 frames`. The feeder thread can still fail to start, for example without enough memory. Then sound effects work, but streams don't go on after their buffer is empty.

Without a device, all functions can still be called. Those that play something return a null handle, and most others do nothing. `Set_Group_Gain`, `Set_Master_Gain` and `Set_Channels` remember their values for `Init`, and `Stream_Seconds` and `Find_Named_File` work as usual.

`AudioEngine.End()` stops the threads first, and then frees the sounds, the streams, the device and the cache, in this order. It can be called more than once, including from `Emergency_Exit`.

`Call_Back()` (`code/conquer.cpp`) calls `AudioEngine.Sound_Callback()`, `Sound_Effect_AI()`, `Theme.AI()` and `Speak_AI()`, but only with a device and while the game window has the focus.

## Sizes and times

Most of them are in `code/audio/audiodefs.hh`. The last four sizes are in `code/voc.cpp`, `code/ambient.h` and `code/voxqueue.h`.

| Size | Value |
| --- | --- |
| Mixer | 48,000 Hz, 2 channels, 32-bit float |
| Voices | 64 |
| Sounds that play or wait | 128 |
| Streams | 8 |
| Audio files per sound effect | 32 |
| Commands that wait for the mixer | 512 |
| Highest playback rate of a file, compared with 48,000 Hz | 4 times |
| Sample cache | 64 MB |
| Largest sample, decoded | 8 MB |
| Buffer of a file stream | At least 5 seconds |
| Buffer of a movie | At least 4 blocks |
| Sound effects on the map that follow the view | 64 |
| Static sounds on the map | 200 |
| Ambient sounds | 256 |
| Waiting EVA lines | 8 |

Buffers are rounded up to a power of two. At 22,050 Hz, the buffer of a file stream has 131,072 frames, or about 5.9 seconds.

| Time | Value |
| --- | --- |
| Period of the device | 10 ms, 3 periods |
| Pause of the feeder thread between two passes | 16 ms |
| Fade of `Stop`, and of the focus pause | 5 ms |
| Fade of a new volume or pan | 50 ms |
| Fade of `End` | 250 ms |
| Attempts to start a lost device | Every 2,000 ms |
| Attempts to open it again | After 10,000 ms |
| Wait of a sound with `Control=QUEUE` until it is given up | 2,000 ms |
| Messages about lost commands | At most every 1,000 ms |

## Device

`AudioDeviceClass` (`code/audio/audiodevice.h`) is the interface for the output. `code/audio/audiodevice_ma.cpp` implements it with miniaudio, and `NullAudioDeviceClass` is for tests. The feeder thread also calls `Start`, `Close` and `Open`, so another implementation has to allow that.

On Windows, miniaudio uses WASAPI, DirectSound or WinMM. It also decodes WAV, Ogg Vorbis, FLAC and MP3, and resamples files to 48,000 Hz. Only these parts of it are compiled. Its defines are `PUBLIC` in `thirdparty/CMakeLists.txt`, because every file that includes its header needs the same ones.

The mixer always works at 48,000 Hz with 2 channels. If the hardware uses a different sample rate, miniaudio converts the audio to that rate, even after a switch to another output device. The device can use periods different from those the engine requests.

A device is lost if it stops without a call of `Stop`, for example because it was unplugged. Until it works again, the feeder thread runs the mixer without output, so sounds end and movies go on as usual.

## Mixer

A voice plays the audio files of a sound effect or a stream. The game thread changes it with commands, which the mixer runs at the start of each period. Each command has the number and the generation of its voice, so one for a sound that has already ended does nothing.

The state of a voice decides which thread may change its data:

| State | Thread |
| --- | --- |
| Free, allocated, done | Game |
| Playing, paused, stopping | Mixer |

Anything that starts a voice has to finish its sequence before the command is sent, and must not change it while the voice plays.

### Loudness

The loudness of a voice is the product of these levels: the volume of the sound, its pause, its group, the ducking of the group, the master level and the focus pause. The result is limited to 0 to 1 and converted to a gain of `level^(5/3)`. All of them change in short fades. If the mix is louder than 0.9, it is softly limited.

With pan, the left side is `gain x min(1, 1 - pan)` and the right side `gain x min(1, 1 + pan)`.

### Pauses

When the window loses the focus, all voices and the levels of the groups stop where they are. So nothing ends until the focus returns, except a sound that was already paused and is then stopped. Until then, the streams of stopped sounds aren't free either.

### Lost commands

If too many commands are waiting, new ones are lost, and the debug log has `Audio: <n> commands dropped`.

- A new sound doesn't start, and the handle is null. With `Control=QUEUE`, the handle is valid, and the sound tries again on every update until 2,000 ms have passed. It does the same if it doesn't fit into `Limit` or `Channels`.
- A sound with `Control=PREDELAY` and a `Delay` has a handle before it starts. If the start fails after the delay, it ends, even with `QUEUE`.
- A loop with a `Delay` ends if its next repetition can't start.
- A changed volume or pan isn't stored, so the next call with the same value sends it again.
- A lost `Stop` makes the handle invalid, but the sound can go on. `Cut` and `Stop_Stream` still work with this handle, but the command of `Cut` can be lost as well. `Is_Finished()` shows whether the sound has stopped.

Normally, a volume or pan with the same value as before sends no command, so it can be set on every update. `Set_Volume` with a time sends one even then.

## Sample cache

The cache has the decoded audio files of sound effects, with 16 bits and 1 or 2 channels. Files with more channels don't play.

- File names are case-insensitive, and the game checks extensions in a [fixed order](/systems/sound-effects/#audio-files).
- Until `End`, the cache remembers which extension it found or that it found no file. If a MIX file adds the sound later, for example for a mission, the game still doesn't find it.
- When the cache is full, the samples that haven't been used for the longest time are removed. Those that a voice is playing aren't, even if the cache gets larger than its limit. A loop with a `Delay` doesn't protect its samples during the silence.
- A sample that was removed is read again from its file, with the same extension.
- An AUD in memory is recognized by its address and contents, so the same buffer can be used for another sound. `Play_Sample` gives it the highest priority, 255, if nothing else is set.

## Streams

A stream reads its file in pieces. If all streams are in use, `Open_Stream` returns a null handle and logs `Audio: no free stream for <file>`. The handle is also null for a missing file, and for one that it can't decode, with `Audio: cannot decode <file>` in the log. AUD files are recognized by their contents, not by their extension.

- `Set_Stream_Loop` has an effect when the feeder thread reaches the end of the file. The player hears the end later, because the audio in the buffer comes first. If the file has already ended without a loop, turning it on has no effect.
- `Stop_Stream` closes the file before it returns. `Stop`, `End` and `Fade` only stop the sound, and its file is closed later. The stream is free when the sound is finished.
- `Stop_All_Streams` closes all files and waits up to 250 ms in total for the sounds to end. For each stream that isn't finished by then, it logs `Audio: stream <n> did not stop in time`. It doesn't stop streams with another source.
- `Stream_Seconds` returns the length of a file without playing it, or 0 if the file is missing, doesn't have a length or is longer than 24 hours.

### Other sources

For audio that doesn't come from a file, derive a class from `AudioStreamProducerClass`. `Fill` adds audio to the buffer and returns `false` at the end, `Close` is called when the stream is detached, and `Min_Ring_Frames` returns the smallest buffer that `Fill` can work with. The audio has 16 bits and 1 or 2 channels. `Fill` is also called after it has returned `false`, until the stream is detached. The movie player (`code/audio/audiomovie.cpp`) is an example. The order is important:

1. `AudioEngine.Acquire_Stream_Slot(&stream)` returns the number of the slot, or -1 if none is free.
2. `stream->Init(frames, channels, rate)` sets the size of the buffer. If it returns `false`, release the slot.
3. `AudioEngine.Feeder_Ref().Attach(slot, stream, producer)`. It returns `false` if the slot is in use or the buffer is too small for the producer. Then release the slot. Otherwise, `Fill` runs on the feeder thread from now on.
4. `AudioEngine.Events().Start_Stream(stream, group, volume, pan)` returns the handle. If it is null, detach the producer and release the slot.
5. To stop, call `AudioEngine.Feeder_Ref().Detach(slot)`, set the stream's `EndOfInput`, and then call `Stop` on the handle. With `EndOfInput`, the sound ends even if the command of `Stop` is lost. After `Detach`, the producer can be deleted.
6. Wait until `Is_Finished()` is `true`, and only then call `AudioEngine.Release_Stream_Slot(slot)`. A loop that waits for it has to call `AudioEngine.Sound_Callback()`, or it never ends. While the window has no focus, the wait can take until the focus returns.

### Movies

Only one movie can have sound at a time, with 8 or 16 bits and 1 or 2 channels. Two blocks are in the buffer before it starts.

The time of the movie comes from its sound: the audio that the mixer has read, without what the device hasn't played yet and without blocks that were repeated because the next one was late. If the mixer stops reading after the first audio was heard, the time goes on with the clock of the computer, except while the movie is paused.

## Handles

All sounds have the same kind of handle, `AudioHandle`. You can safely use a null handle or the handle of a sound that has ended. Calls on either handle do nothing.

| Function | Result |
| --- | --- |
| `Is_Playing()`, `Is_Valid()` | `false` after `Stop`, `Fade` or `Cut`, or if the sound was replaced or has ended, even if it is still fading out. `true` during the fade of `End`, and while the sound waits or is paused |
| `Is_Finished()` | `true` when the sound is silent and doesn't use its data anymore. Also `true` for a null handle |
| `Type()` | The `AudioEventTypeClass` of a sound effect. Null for all other sounds, and for a sound that has ended |

| Function | Effect |
| --- | --- |
| `Stop()` | Stops the sound with a fade of 5 ms |
| `Fade(ms)` | Stops it with a fade of this length. 0 or less is 5 ms |
| `Cut(ms)` | Like `Fade`, but also makes the fade shorter for a sound that is already fading out |
| `End()` | Fades out in 250 ms and plays the decay sound of the effect. A paused sound ends immediately |
| `End_Looping()` | Lets a loop play to the end of the current repetition, then its decay sound |
| `Pause(ms)`, `Resume(ms)` | Stops the sound at its position, and lets it go on. No effect while the sound waits, for example between two repetitions |

A handle is a 32-bit number, 0 for the null handle. The lowest 8 bits are the position in the list of sounds, and the next 23 the generation, which is never 0 and changes each time a sound ends. The highest bit is always 0.

`Limit` applies only to sound effects. [`Channels`](/keys/channels/) applies to all nonstreaming sounds in the sound effects and system sounds groups. It is `16` by default, and at most `32` in `sound.ini`. `Set_Channels` allows up to `64`. Sounds that were stopped with `Stop` or `Fade` aren't counted anymore while they fade out. If too many are playing, a new one [replaces the weakest](/systems/sound-effects/#too-many-sounds) or doesn't play. Streams aren't replaced, but each of them needs one of the voices.

## Groups

| Group | Audio | Volume |
| --- | --- | --- |
| `AUDIO_GROUP_SFX` | Sound effects | Sound slider |
| `AUDIO_GROUP_MOVIE` | Movies | Sound slider |
| `AUDIO_GROUP_SPEECH` | EVA | Voice slider |
| `AUDIO_GROUP_MUSIC` | Music | Music slider |
| `AUDIO_GROUP_SYSTEM` | Test sound of the voice slider, with `Voice_Sound_Effect` | Not changed by any slider |

`Set_Duck(group, level, ms)` makes a group quieter without changing its volume, until it is called again with 1. The change takes `ms`, or 250 ms with 0 or less. The movies on the radar do this: they set effects, EVA and music to 0.5 in 250 ms, and back to 1 after the last movie.

## Tests

These tests in `tests/` run without the game and without a sound device: `audiocache`, `audioevent`, `audiohandle`, `audiolevel`, `audiomixer`, `audioring`, `audiostream`, `soundini`, `themeini` and `voxqueue`.
