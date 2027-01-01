# The replay format layer

`code/replay/` writes and reads replay files in the format that [REPLAY-FORMAT.md](REPLAY-FORMAT.md) defines. The game uses it to record matches and to play replays. The sections below give the behavior of each part and the decisions that the format leaves to an implementation. The format and the meaning of every field are in the specification.

## Files

| File | Content |
| --- | --- |
| `replay.hh` | The engine name and data version of OpenTS, section tags, codecs, the seal version and interval, the flush interval, the section 10 limits as `LimitsType`, and the enumerations of `replay.proto` |
| `replayfields.hh` | The field number of every field of `replay.proto`, and of the fields that only OpenTS has |
| `replaymessages.h`, `.cpp` | One struct per message, including the `INIT` message of OpenTS, with `Encode`, `Decode`, `Check_Limits`, `Check_Order`, `Check_Income_Kinds`, and `IncomeKindSet` |
| `replayseal.h`, `.cpp` | `S0`, the canonical bytes of a frame, the seal chain, and the seal verifier |
| `replaywriter.h`, `.cpp` | `FileWriter`, which writes a replay file |
| `replayreader.h`, `.cpp` | `FileReader`, which reads a replay file, `Verify_Seals`, and `Verify_File` |
| `replayrecorder.h`, `.cpp` | `ReplayRecorderClass`, which collects what happens in each frame of a game and writes it with `FileWriter` |
| `replayplayback.h`, `.cpp` | `ReplayPlaybackClass`, which opens a replay from OpenTS, returns its events frame by frame, and compares the game with it |

These files in the same folder use the rest of the engine and are not part of the layer:

| File | Content |
| --- | --- |
| `replayrecorder_game.cpp` | The functions of `ReplayRecorderClass` that need the running game, for example to store its players, events and defeated houses |
| `replayplayback_game.cpp` | The functions of `ReplayPlaybackClass` that need the running game. They find the map of a replay, prepare its game, and turn the recorded events into events of the engine |
| `_replayrecorder.cpp`, `_replayplayback.cpp` | The objects that the game uses, `ReplayRecorder` and `ReplayPlayback` |

`code/launch/launcher_replay.cpp` decides which matches are recorded, and to which file. It starts and verifies replays, and writes the result of a playback.

The layer uses these files outside `code/replay/`, which the launch interface also uses:

| File | Content |
| --- | --- |
| `code/proto/message.h` | What the message structs of both schemas share: the fields a decoder keeps without reading, the string and player limits as `LimitsType`, and `RuleError` and `RuleBreak` |
| `code/proto/messagecodec.h` | The encoder and decoder helpers for the files that define message structs. Only those files include it |
| `code/launch/launchfields.hh` | The field number of every field of `launch.proto` |
| `code/launch/launchmessages.h`, `.cpp` | One struct per message of `launch.proto`, including the `Game` message of `LNCH` and the `Statistics` message of `STAT`, with `Encode`, `Decode_Request`, and `Decode` for a game, statistics or a result |

The Protocol Buffers wire encoding is in `code/proto/` and raw deflate streams are in `code/`, because they are not specific to replays. `code/proto/wire.h` declares the varint, zigzag, and fixed-value functions, the field writer, and a bounded field reader in namespace `ProtoWire`. `code/deflate.h` declares `DeflaterClass` and `InflaterClass`. `replaymessages.h` declares the `ProtoWire` names in `Replay`, so replay code uses them without a prefix.

The files of the layer use no engine types. Besides the standard library, they use `code/proto/wire.cpp`, `code/deflate.cpp`, `code/sha256.cpp`, `CRC::Memory` from `code/crc.cpp`, the UTF-8 checks of `code/utf8.cpp`, the `FileClass` interface of `code/wwfile.h`, and, through `code/deflate.cpp`, the miniz copy described in [Building OpenTS](../BUILDING.md). `tests/layers/layers.toml` places the `replay` and `proto` directories and the `deflate` file in the `core` layer, and lists the files that use the rest of the engine under `sim`.

## One frame

`Main_Loop` does this for each frame. When a replay is verified, only steps 2 to 4 run, without input, drawing or a frame rate limit.

1. Before the first frame, `Launcher.Start_Recording` starts the recording. In a replay, `Launcher.Start_Playback` compares the start state.
2. In a replay, `ReplayPlayback.Begin_Frame` reads the record of the frame. If it returns false, the replay is over: the verification ends, or the game stays at this frame until the viewer leaves. While the replay is paused, the other steps are skipped.
3. `ReplayRecorder.Begin_Frame` writes the record of the previous frame and starts a new one.
4. `Queue_AI` calls `Record_Hash` and `Record_Defeats`, and `Record_Event` for each event before it is executed. After the event, it calls `Record_Event_Result`. In a replay, it calls `Check_Hash`, gets the events from `Get_Next_Event`, and calls `Check_Event_Result` after each one.

When the scenario ends, `Launcher.Finish_Recording` finishes the recording. `Launcher.Finish_Playback` stores the result of a playback and closes the replay.

## Messages

Each message of `replay.proto` and `launch.proto` is a struct in the `Message` namespace of its module, with the same name as in the schema, such as `Replay::Message::Frame`, `Replay::Message::PlayerMessage`, and `Launch::Message::Game`. The codec functions are declared in the same namespace, where argument-dependent lookup finds them. The module namespace also declares the public ones, so `Replay::Decode` and `Launch::Encode` work too. Other names in a module namespace are not messages: `Launch::Game` is a launch's game after its rules are checked, and `Launch::Message::Game` is the message it is read from.

`Encode` writes the canonical bytes of section 1 of the specification: fields in ascending number, zeros left out except in `optional` fields and `oneof` members, repeated numbers packed, and varints in their shortest form.

`Decode` accepts any valid encoding and replaces the struct it is given. When a non-repeated field appears more than once, the last one counts. For a message field the last one replaces the earlier one completely, while a protobuf library would merge them. Repeated numbers are read packed or unpacked.

Each of these makes the whole message malformed:

- wire types 3, 4, 6, and 7
- a field number of 0 or past 2^29 - 1
- a value or length that runs past the end of the input
- a varint longer than ten bytes or past 64 bits
- a string field that is not valid UTF-8

Every struct keeps the fields its decoder did not know in `Unknown`, with their tags, and `Encode` writes them back among the known fields in ascending field number. A known field with another wire type is also kept there, as protobuf parsers do. The engine-private fields of OpenTS are members like the others: `RecordingInfo::Build` and `Event::Rejected`. In a replay of another engine their numbers mean something else, so check `RecordingInfo::Engine` before you use them.

`Encode` writes strings as given and does not check them. `Is_Map_Path` checks that a path can be stored in `RecordingInfo.map_path`, which has to be relative and without `..`. The caller changes its separators to `/`. Callers that fill a message from engine text use `UTF8::Clean` from `code/utf8.h`. It replaces each maximal invalid UTF-8 sequence with U+FFFD, as Python's and .NET's decoders do, and cuts the result on a character boundary at a byte limit.

`Check_Limits` applies the section 10 limits to a decoded or prepared message: string lengths, the player, house, and income kind counts, the events in a record, and each payload and sealed payload.

`Decode` with a `LimitsType` applies the same limits while it reads `RecordingInfo`, `Game`, `Frame`, or `Statistics`. It checks every occurrence of a string or payload, including one that a later occurrence replaces. It stops at a player, house, event, or income kind past its count limit before decoding it, so a forged count allocates nothing past the limit. It returns false and fills a `RuleBreak` with `TOO_LONG` or `TOO_MANY` and the field past its limit. On a malformed message it returns false and leaves the `Error` at `NONE`.

`Check_Order` checks the orders the format sets: players by house, options by key in byte order, colors by number, and seals by `through`. Allies, defeated houses, and a campaign's global flags must ascend without repeats, and a house must not be listed among its own allies.

`Check_Income_Kinds` returns `INVALID` when two entries of `RecordingInfo.income_kinds` have the same `number` or the same `id`, or an entry has an empty `id`. `IncomeKindSet` is built from a `RecordingInfo`, and its `Check` returns `INVALID` when an `Income` entry of a record uses a `kind` that the `RecordingInfo` does not list. `FileWriter` and `FileReader` each build one from `INFO` before the first record.

`Check_Limits`, `Check_Order`, `Check_Income_Kinds`, and `IncomeKindSet::Check` return a `RuleBreak` for the first rule a message breaks, or one whose `Error` is `NONE`. A `RuleBreak` names the field by its message in the schema and its number, such as `Frame` and 3 for `Frame.events`, and gives one of these errors:

| `Error` | Rule broken |
| --- | --- |
| `TOO_LONG` | A string, payload, or sealed payload is longer than its limit |
| `TOO_MANY` | A repeated field has more entries than its limit |
| `NOT_ASCENDING` | A list is out of the order the format sets, or repeats a value |
| `INVALID` | An income kind entry or an `Income` entry fails `Check_Income_Kinds` or `IncomeKindSet::Check` |

## Launch requests

`launchmessages.h` defines the messages of `launch.proto` as structs in namespace `Launch::Message` that encode, decode, and keep unknown fields as the replay messages do. `Encode` leaves out a present `Network`, `Tunnel`, `Fixture`, or `CheckpointCheck` whose encoding is empty, as it leaves out any empty message field that is not repeated, and writes a verb even when its encoding is empty.

`Decode_Request` decodes a request file and checks only its encoding. It returns the first of these that applies:

| Result | When |
| --- | --- |
| `MALFORMED` | The top-level fields are not a valid encoding, or the file is larger than 1 MiB |
| `VERSION` | `version` is not 1; a request without it is version 0 |
| `TEXT` | A string is not valid UTF-8 |
| `MALFORMED` | A message inside the request is not a valid encoding, or lists more than 64 players or peers |
| `NO_VERB` | No verb that version 1 defines is set |
| `NONE` | The request can be passed to the code that runs its verb |

When both `TEXT` and the second `MALFORMED` apply, the problem that comes first in the file decides.

Whatever the result, `Decode_Request` fills `Version`, `ResultPath`, and `RequestId` from the top-level fields it could read, so that the caller can report a rejected request to the launcher. A result path or request id that is not valid UTF-8 stays empty. When a request sets two verbs, the last one in the file counts, as for any non-repeated field that appears twice. The code that runs a verb checks the rules for its content.

`Decode` for a `Result` returns false on malformed input, as the replay message decoders do.

## Writing

`FileWriter` writes one recording into a `FileClass` that the caller opened for writing and left empty:

1. `Begin` takes `INFO`, `LNCH`, `INIT`, and optionally `MAP`, checks them, and keeps them in memory. It writes `seal_version` 1 into `INFO`, because it computes version 1 seals.
2. The first `Put_Frame` that produces a record, or `Close`, writes the preamble, these sections, and an open `FRMS` header together, and flushes the file.
3. `Put_Frame` takes a frame number and its record. It computes `skipped`, fills `seals` with the interval seals that belong on the record, and writes the record into the frame stream. A record with nothing in it is not written.
4. `Put_Checkpoint` compresses a checkpoint at once and keeps it in memory until `Close`. Checkpoint frames must ascend. A recording that is never closed has no checkpoints.
5. `Close` takes the summary and, optionally, the statistics. It ends the frame stream, writes the raw size and then the stored size into the `FRMS` header, flushes, and appends the checkpoints, `STAT`, and `END`. The writer fills `RecordingSummary.seals`, which then lists every interval seal and the final seal.

`INFO`, `LNCH`, and `END` are stored uncompressed, so a program that lists replays reads them without inflating. `MAP`, `INIT`, `CKPT`, `STAT`, and the frame stream are raw deflate. The writer sync-flushes the frame stream and calls `FileClass::Flush` after every 60 records and when `Flush` is called, so a crash loses at most the records since the last flush. Before anything is in the file, `Flush` writes nothing and returns `OK`.

Each call returns one of:

| Result | When |
| --- | --- |
| `OK` | The call was carried out |
| `REJECTED` | The input breaks a limit, an ordering rule, or an income kind rule, a checkpoint frame does not ascend, or records were written and the summary has no `last_frame` or one before the last record. Nothing was written and recording continues |
| `STATE` | The call does not fit the recording's state, such as a second `Begin`, a frame after `Close`, or a frame number at or before the last record's |
| `FAILED` | A write, seek, or flush of the file failed, the file is not open, a write would end past 2 GiB, or memory ran out. The writer has stopped, and every later call returns `FAILED` and writes nothing |

No call throws. If a call fails once the first sections are in the file, the file is still a replay and has at least the records up to the last flush. It has no `END`, except that `END` may be present when the last flush of `Close` is what failed.

The writer writes the `FRMS` sizes by seeking back to the header, and seeks to the end of what it wrote before it appends again. `FileClass` positions are `int`, so a write that would end past 2 GiB fails. Open the file under its final name, since an unclosed file is still a replay.

A synthetic recording with a 32-bit hash on every frame and an order every 50 frames stores its frame stream in about 6 bytes a frame: about 1.3 MB an hour at 60 frames a second. No recorded game has been measured.

## Reading

`FileReader::Open` reads the preamble and every section header from a `FileClass` that the caller opened for reading, one small read per section, and checks the section structure. It returns one of:

| Result | When |
| --- | --- |
| `OK` | The file can be read |
| `NOT_REPLAY` | The file is shorter than the preamble or does not start with `CNCR` |
| `VERSION` | The container version is not 1 |
| `MALFORMED` | A section other than `FRMS` is open, a closed section has an open raw size, a stored section's two sizes differ, the sections break the table of section 2, or `INFO`, `LNCH`, or `END ` uses a codec other than 0 or 1 |
| `LIMIT` | A section's raw size is past the limit of its tag, for any codec |
| `IO` | The file could not be read up to the size it reported |
| `MEMORY` | Memory ran out |

The reader seeks and reads only within the size the file reports, so a cut or malformed file causes no failed seek or read. A file that is not open reads as empty, and `Open` returns `NOT_REPLAY`. A file past 2 GiB cannot be read, because `FileClass` sizes and positions are `int`.

No call of the reader throws. When memory runs out, a `Reader` call returns `MEMORY`, `FrameReader::Next` fails with `Error` set to `MEMORY`, and `Verify_Seals` and `Verify_File` report `MALFORMED` with `Error` set to `MEMORY`.

The structure check requires:

- `INFO` first and `LNCH` second
- one `INIT`, and at most one each of `MAP`, `FRMS`, `STAT`, and `END`
- `MAP` and `INIT` before `FRMS`, and `CKPT` and `STAT` after it
- `FRMS` whenever `END` is present
- no section after `END`

A file cut before its `INIT` ends is malformed, as the specification says.

The reader uses the stored size to skip a section with a shared tag it does not know, an engine-private section, and a section with a codec it does not know. Each still counts for the order: none may come before `LNCH` or after `END`. A known tag counts for the order and number of sections with any codec, so a second `MAP` is malformed even when its codec is unknown. `Find` does not return a section with an unknown codec, and `Unknown_Codec` reports that `INIT` or `FRMS` has one.

Truncation follows section 2 of the specification. A section header cut short is ignored, and so is a closed section whose body runs past the end of the file, except `FRMS`, which is then read as an open section. A raw size is checked against its limit before anything is allocated for the section. `Get_Body` returns `MALFORMED` for a deflated body whose stream ends before its stored size, or that inflates to more or fewer bytes than its raw size.

`Get_Frame` returns `CUT` on every call when the file has no `FRMS` with a codec the reader knows. Otherwise its first call reads `INFO` with `Get_Info` for the income kind table. When that read fails, the step is `FAILED` and `Frame_Error` returns the result of `Get_Info`. After that, `Get_Frame` returns the records in order with their frame numbers, and then one of the steps below. After `Rewind_Frames`, the next call returns the first record again, even after a failure.

| Step | When |
| --- | --- |
| `END` | The zero length that ends the stream. A closed stream has nothing after it, its deflate stream ends at the stored size, and its inflated size matches the raw size |
| `CUT` | An open stream ran out of input, or its deflate data turned invalid. A final record cut short is discarded |
| `FAILED` | The stream cannot be read further, and `Frame_Error` returns the reason |

`Frame_Error` returns one of:

| Result | When |
| --- | --- |
| `MALFORMED` | A record is broken, its `defeated` list is not strictly ascending, it has income of a kind `INFO` does not list, or its frame number is past 2^32 - 1. Also a closed stream that has invalid deflate data, ends without its terminator, has a byte after it, or does not match its stored or raw size |
| `LIMIT` | A record is past 1 MiB or past a limit of its contents |
| `IO` | The file cannot be read |
| `MEMORY` | Memory ran out |

A closed `FRMS` whose stored size runs past the end of the file is read as an open one, so invalid deflate data in it also ends the stream with `CUT`. If a closed stream inflates to bytes after its terminator, `Get_Frame` fails as soon as it reaches them and does not keep them.

`Get_Info`, `Get_Launch`, and `Get_Statistics` decode with the reader's limits and return `LIMIT` for a value past one. `Get_Info` also returns `MALFORMED` when the income kind table fails `Check_Income_Kinds`.

`Get_Checkpoint` returns `MALFORMED` for a checkpoint whose state does not match its `crc32`. `Check_Checkpoints` reads every checkpoint in full and returns `MALFORMED` when a state does not match its `crc32` or the frames do not ascend. It compares the decoded `frame`: its last occurrence, narrowed to 32 bits.

`Get_Checkpoint_Frame` inflates only the first bytes of a checkpoint and reads an absent `frame` as 0. It gives the decoded frame only for a checkpoint that starts with its one `frame` field, as a canonical writer writes it, so `Open` does not use it to check the order of checkpoints.

`Verify_Seals` reads `INFO`, `LNCH`, `INIT`, the frame stream, and `END `, recomputes the chain, compares it with every seal in the records and in `END `, and checks the checkpoints as `Check_Checkpoints` does. It returns one of:

| Status | When |
| --- | --- |
| `VERIFIED` | Every seal in the file matches, and each interval seal is on the first record after its interval |
| `MISMATCH` | A seal has another value, or `END ` lists a seal the chain does not give; `FirstMismatch` gives the first such `through` |
| `NOT_CHECKED` | The file is not verified: its `seal_version` is not 1, or `INIT` or `FRMS` uses a codec this reader does not know, so its seals are not compared |
| `MALFORMED` | A record follows `last_frame`, or the summary has no `last_frame` and there are records (`LateRecord` gives the frame); an interval seal is missing from the first record after its interval or is on another record, or `END ` lists fewer seals than the chain gives (`FirstMisplaced`); a checkpoint fails `Check_Checkpoints`; or the file cannot be read, with the read error in `Error` |

The verifier first counts the intervals that end before a record or before `last_frame`. When the record or `END ` has fewer seals than these intervals need, the file is malformed, and the verifier stops without computing their seals. A forged frame number therefore cannot make it seal millions of intervals.

A malformed file is reported as `MALFORMED` even when its `seal_version`, or the codec of `INIT` or `FRMS`, is unknown. An unclosed file is checked as far as its frame stream goes. After `Verify_Seals`, `Get_Frame` starts with the first record again.

`Verify_Seals` reads `LNCH` only as bytes and does not read `MAP ` or `STAT`, so a file it reports `VERIFIED` can still be malformed, for example by a `Player.country_name` that is not valid UTF-8.

`Verify_File` gives the result of section 11 of the specification. It calls `Open`, reads `INFO` with `Get_Info`, `LNCH` with `Get_Launch`, the `MAP ` body with `Get_Body`, and `STAT` with `Get_Statistics`, and then calls `Verify_Seals`. The first read that fails decides the result. If none fails, the report of `Verify_Seals` decides it:

| Status | When |
| --- | --- |
| `NOT_REPLAY` | `Open` returns `NOT_REPLAY` or `VERSION` |
| `MALFORMED` | A read returns `MALFORMED`, `IO`, or `MEMORY`, or `Verify_Seals` reports `MALFORMED` with an `Error` other than `LIMIT`. `Error` gives the read result |
| `LIMIT` | A read returns `LIMIT`, or `Verify_Seals` reports `MALFORMED` with `Error` set to `LIMIT`. With the default `LimitsType` the file is malformed |
| `MISMATCH` | `Verify_Seals` reports `MISMATCH`; `Seals` is its report |
| `NOT_VERIFIED` | `Verify_Seals` reports `NOT_CHECKED` |
| `INCOMPLETE` | `Verify_Seals` reports `VERIFIED` and the file has no `END ` |
| `COMPLETE` | `Verify_Seals` reports `VERIFIED` and the file has `END ` |

`Seals` is empty when a read failed before `Verify_Seals` ran.

## Checks

`tests/replay` is a doctest harness that compiles the layer with `launch/launchmessages.cpp`, `proto/wire.cpp`, `deflate.cpp`, `sha256.cpp`, `crc.cpp`, `utf8.cpp`, `rawfile.cpp`, `ramfile.cpp`, `bfiofile.cpp`, `file.cpp`, `file_posix.cpp`, and `file_win.cpp`, and links `opents_miniz`, bimg's copy of miniz. It reads no game data. It covers:

- the SHA-256 test vectors of FIPS 180-2 and the CRC-32 check value;
- `Flush` on `RawFileClass` and on `BufferIOFileClass` with and without a cache, a cache turned on after the file opened, and a cache whose write to the file fails, and `RAMFileClass` over a fixed buffer, growing, and appending its own bytes;
- the wire encoding at its edge values and every malformed form it rejects;
- the field numbers and enumerations against `docs/replay/replay.proto` and `docs/launch/launch.proto`;
- each error of `Decode_Request`, the fields it fills for a rejected request, and every verb and a launch result through an encode and a decode;
- canonical bytes against hand-assembled hex for each kind of field, and 2,000 random frames through an encode and decode;
- deflate round trips, sync flushes, and a stream cut at every byte;
- seal vectors computed with Python's `hashlib` from the byte layouts of section 7, including an empty interval, a final seal on an interval boundary, and a verifier that finds an edited record;
- the writer's section order, flush interval, `REJECTED` results, and a file whose write, seek, or flush fails at every call, with each file it leaves read back;
- the reader on a file cut at every byte, the limits, forged sizes and counts, the income kind rules, malformed containers, bytes after a closed stream's terminator, invalid deflate data at the end of an unfinished stream, checkpoints out of order, an allocation failure inside each reader call, and 3,000 mutated files;
- `INIT` and the private fields of OpenTS against hand-assembled hex, and the frames, events and summary of a recorder read back, including a recorder whose write fails;
- playback of a complete, an unfinished and a damaged recording, the differences that it finds, the check of its seals, and replays that it does not open, such as those of another engine or data version;
- the test vectors in `tests/replay/vectors/`: each file's `S0`, seals, and canonical bytes, and the result `Verify_File` gives it, against the manifest, and `launch_play.bin` and `launch_result.bin` decoded and encoded again to the same bytes.

The case `replay.synthetic replay files are written for other readers` writes seven recordings to `tests/replay/out/` under the build directory, for readers in other languages: `minimal.cncr`, `three-intervals.cncr`, `interval-boundary.cncr`, `embedded-map.cncr`, `checkpoint-frame0.cncr`, `sealed-payload.cncr`, and `unclosed.cncr`. Run it after building the `ReplayTest` target:

```powershell
ctest --test-dir build -C Debug -R "replay.synthetic"
```
