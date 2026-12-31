# The saved game format

A saved game is a single `.SAV` file. `code/savefile.cpp` writes and reads it. For the names and folders of the files, and when the game saves, see [Saved games](../manual/content/formats/save-games.md) in the manual.

All integers are little-endian. Offsets start at the beginning of the file.

## Header

| Offset | Size | Field |
| --- | --- | --- |
| 0 | 4 | Signature, the bytes `OTSV` |
| 4 | 2 | Format version, currently 1 |
| 6 | 2 | Flags. Bit 0 is set if the content is compressed with LZO |
| 8 | 4 | Length of the field table |
| 12 | 4 | Offset of the content |
| 16 | 4 | Stored length of the content |
| 20 | 4 | Uncompressed length of the content |
| 24 | 4 | CRC-32 of the stored content |
| 28 | 4 | CRC-32 of the first 28 bytes of the header, continued over the field table |

The header has 32 bytes. The field table follows it directly, and the content follows the field table directly. The offset of the content is only stored so that a later version of the format can put something between the two. In this version, a file with any other offset is rejected.

Both checksums are the CRC-32 of IEEE 802.3, the same as in PNG and gzip: polynomial `0xEDB88320` (reflected), initial value and final XOR `0xFFFFFFFF`. The checksum of the header also covers the field table, so the load dialog can check what it shows without reading the content. The file has to end directly after the content.

## Field table

The field table has the data that the load dialog shows. Each field consists of:

| Size | Field |
| --- | --- |
| 2 | Identifier |
| 2 | Kind: 1 string, 2 integer, 3 file time |
| 4 | Length of the value |
| | The value: string bytes without a terminator, a 4-byte integer, or an 8-byte `FILETIME` |

The identifiers are the `PIDSI_` values in `code/savever.h`, the same numbers as in the saves before this format. `SaveVersionInfo` in `code/savever.cpp` writes and reads the fields.

- The value of a field can have up to 64 KiB, and the whole table up to 1 MiB.
- If there are several fields with the same identifier and kind, the first one is used. Unknown fields are ignored.
- If a string is longer than the buffer for it, it is cut between two characters, so it stays valid UTF-8.

## Content

The content is the state of the game, as `Put_All` in `code/saveload.cpp` writes it through `SaveStreamClass`. It is compressed as a single block with LZO1X-1 if this makes it smaller. Otherwise it is stored as it is, and both lengths in the header are the same.

Before decompressing, the reader checks the stored length and the checksum. Neither the stored nor the uncompressed length can be more than 256 MiB. This is checked before any memory is allocated. The block is decompressed with `lzo1x_decompress_safe`, which stops at the end of the output buffer. The result must have exactly the uncompressed length from the header.

These checks don't make a file safe that somebody has manipulated, because its records are loaded into real game objects. Treat a saved game from an unknown source as untrusted data.

### Object records

The content is a sequence of values and object records, in the order in which `Put_All` writes them. An object record consists of:

| Size | Field |
| --- | --- |
| 16 | Class identifier of the object |
| 4 | Length of the body |
| | The body: the swizzle identity, then the members that `Serialize` of the class writes |

The class identifier is what `Class_ID` of the object returns. It is registered in `code/startup.cpp`. The 16 bytes are those of the COM class that the original game used, because the `Locomotor=` keys in rules files contain them.

The body has all members that `Serialize` of the class writes, one after the other, in the byte order of the computer. They aren't listed here, see the classes.

- **Tactical map:** its body has no swizzle identity, because no pointer in a saved game points to it. It only has the members from `Tactical::Serialize`.
- **Lists of objects:** a 4-byte count, then this number of records. All of them must have the class of the list.
- **Locomotors:** the locomotor of a unit is a record inside the record of the unit.
- **Pointers:** a pointer and a swizzle identity have 4 bytes. They contain a number that the game gives to each object when it saves, starting with 1, and not the address. 0 is a null pointer. So the content is the same for 32-bit and 64-bit builds, wherever the objects are in memory.
- **The cell outside the map:** a pointer to the cell that is used for all positions outside the map is saved as `0xFFFFFFFF`. This cell has no record.
- **Character buffers:** a 4-byte length and this number of characters, without a terminator. The text must be shorter than the buffer. The rest of the buffer is set to zero when it is loaded.

### Loading the records

For each record, the reader creates an object of the registered class and lets it read its body. It then checks that the object has read exactly the length from the record. Only after that, the object finishes loading and can appear on the map or in other lists. When all records have been read, the pointers are filled in.

Loading fails, for example, if:

- an object reads more or less than the length of its record. This happens if a member was added in one build and not in the other. If the object reads less, the debug log has its type and the offset of its record. If it tries to read more, the log only has the position where loading stopped
- a class identifier isn't registered, or a record is longer than the rest of the content
- a record in a list, or in the place of a locomotor, has the wrong class
- the count of a container inside a record is higher than what fits into the rest of the record. This is checked before memory is allocated for it. If the count of a list of objects is too high, loading fails at the first record that is missing
- the text of a character buffer is too long
- a pointer has a number that doesn't belong to any record. The debug log has the type, the record and the source line of each of these pointers

An object whose record fails is deleted, and pointers that haven't been filled in are set to null. But the objects before it stay, some of them on the map or in other lists. If loading fails, the caller therefore has to clear the game and can't continue it.

## Versions

A saved game can only be loaded if both of its versions fit:

- **Format version,** in the header: how to read the file. It only changes if the layout in this document changes. A file with a higher version than the reader supports is rejected, and so is a file with version 0 or an unknown flag. A new flag can therefore mark content that is stored in another way, without a new format version.
- **Internal version,** `PIDSI_INTERNAL_VER` in the field table: the version of OpenTS and the serial of the build that wrote the file. It has to be the same as `ExpectedGameVersion` in `code/saveload.cpp`. Otherwise the save isn't in the list and can't be loaded.

`ExpectedGameVersion` has the version of OpenTS in its low three bytes, as `major << 16 | minor << 8 | patch`, and `GameVersionSerial` in the top byte. If you change the code:

- Raise `GameVersionSerial` by one in each commit that changes what a `Serialize` function writes or what the simulation computes. Otherwise two development builds of the same version would load each other's saves and read them incorrectly.
- Set it to 0 in the commit that changes the version of OpenTS.

The LAN lobby and `Build_Number` only use the version of OpenTS, so builds with a different `GameVersionSerial` can still join each other if their [network product ID](RELEASING.md#saves-and-network-games) is the same.

### The test for the serial

`tests/saveserial` fails if the code of a function that saves or computes a checksum has changed. Comments and whitespace don't matter. The message says what to do, and the skill [save-serial-lockfile](../.agents/skills/save-serial-lockfile/SKILL.md) has all the steps. The test looks at:

- all functions with `SaveStreamClass` in their parameters or `Serialize` in their name, except `SaveFileClass::Serialize_Fields`, which belongs to the format version
- `Compute_CRC`, `Compute_Game_CRC`, `Object_CRCs`, `Add_CRC`, `Put_All` and `Get_All`
- the macro `SERIALIZE_BIT`

It can't notice if the type of a member changes in a header. This changes the saved data too, so raise the serial yourself.

## Errors

`SaveFileClass::Read` and `Read_Fields` return one of these if they can't read a file:

| Result | Reason |
| --- | --- |
| `RESULT_MISSING` | There is no file with this name, or it can't be opened |
| `RESULT_NOT_A_SAVE` | The file doesn't start with the signature. This includes the saves of older versions, which were OLE compound documents. They can't be converted |
| `RESULT_UNSUPPORTED_VERSION` | The format version is 0 or higher than the reader supports, or there is an unknown flag |
| `RESULT_CORRUPT` | A length, a checksum or the compressed block is wrong. Examples are a file that is cut off, a field table above 1 MiB, content that doesn't follow the field table directly, and content above 256 MiB |
| `RESULT_NO_MEMORY` | The file is within the limits, but there isn't enough memory |

`Read` checks the header before it reads or allocates anything else. `Read_Fields` only reads the header and the field table, so it is fast enough for a list of all saves, but a save with damaged content is still in the list.

`Load_Game` reads and checks the whole file before it clears the current game. If the file is rejected here, the state of the game hasn't changed. An error in the object records is only found after that.

## Writing

`SaveFileClass::Write` creates the whole file in memory, writes it with `.tmp` after its name, flushes and closes it, and then replaces the old file with `MoveFileExA` and `MOVEFILE_REPLACE_EXISTING`. If this fails, the old file stays, the `.tmp` file is deleted, and the result is `RESULT_WRITE_FAILED`. If the program is interrupted while it writes, the old file stays too, but the `.tmp` file can be left. The next successful save with this name replaces it.

The limits are the same as for reading: 256 MiB of content, 64 KiB for a field and 1 MiB for the field table. If one of them is exceeded, nothing is written, and the result is `RESULT_TOO_LARGE`.

## Tests

`tests/save` tests `code/savefile.cpp` with the LZO library, without files of the game. It covers writing and reading, reading only the fields, replacing a file and an old `.tmp` file, the limits, and damaged files: cut off in each part, with a changed byte in each part, with a gap before the content or an extra byte at the end, with a higher version, an unknown flag, or a block of the wrong length.
