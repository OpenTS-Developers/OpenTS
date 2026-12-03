# The saved game format

A saved game is one `.SAV` file written by `code/savefile.cpp` and read back by
it. This document owns the layout. Where the files live, how they are named,
and when they are written is on the manual's
[save games page](../manual/content/formats/save-games.md).

Every integer is little-endian. Offsets are from the start of the file.

## Header

| Offset | Size | Field |
| --- | --- | --- |
| 0 | 4 | Signature, the bytes `OTSV` |
| 4 | 2 | Format version, currently 1 |
| 6 | 2 | Flags; bit 0 set when the content is LZO-compressed |
| 8 | 4 | Length of the field table |
| 12 | 4 | Offset of the content |
| 16 | 4 | Stored length of the content |
| 20 | 4 | Uncompressed length of the content |
| 24 | 4 | CRC-32 of the stored content |
| 28 | 4 | CRC-32 of the first 28 bytes of the header, continued over the field table |

The header is 32 bytes, the field table follows it directly, and the content
follows the table directly. The content offset is recorded rather than assumed
so a later format version can put something between the two; this version
refuses a file whose offset says otherwise. A field table is refused above
1 MiB, since a listing is a dozen short fields.

Both checksums are the CRC-32 of IEEE 802.3, polynomial `0xEDB88320`
reflected, initial value and final complement of all ones, as PNG and gzip
use it. The header checksum continues over the field table so a listing can
verify what it shows without reading the content.

## Field table

The fields are what the load dialog lists a save by. Each is:

| Size | Field |
| --- | --- |
| 2 | Identifier |
| 2 | Kind: 1 string, 2 integer, 3 file time |
| 4 | Length of the value |
| | The value: string bytes without a terminator, a 4-byte integer, or an 8-byte `FILETIME` |

The identifiers are the `PIDSI_` values in `code/savever.h`, the same ones the
compound-document property set carried before this format. A field holds at
most 64 KiB. A reader takes the
first field that matches both identifier and kind and ignores the rest, so a
field it does not know costs nothing. A string longer than the buffer it is
read into is cut on a character boundary, so a shortened description stays
UTF-8. `SaveVersionInfo` in `code/savever.cpp` is the only writer and reader.

## Content

The content is the game state: the bytes `Put_All` in `code/saveload.cpp`
writes through `SaveStreamClass`, compressed as one block with LZO1X-1 when
that makes it smaller, and stored as it is otherwise. The reader checks the
stored length and checksum before decompressing, and refuses a block that does
not expand to exactly the recorded length. An uncompressed length above 256 MiB
is refused before anything is allocated for it.

The block is decompressed through `lzo1x_decompress_safe`, which stops at the
end of the output buffer, so a block forged to expand past the recorded length
is refused rather than written past it. The records after the header are still
read into live objects, so treat a save file from an untrusted source as
untrusted input.

### Object records

The state is a sequence of values and object records in the order `Put_All`
names them. An object record is:

| Size | Field |
| --- | --- |
| 16 | The class identifier of the object |
| 4 | Length of the record body |
| | The body: the swizzle identity, then the members the class's `Serialize` names |

The tactical map's body has no swizzle identity, since no pointer in a save can
name the map; it holds only the members `Tactical::Serialize` names.

The class identifier is the `ClassID` the object's `Class_ID` reports, the
same one registered in `code/startup.cpp` and, for a locomotor, named by the
`Locomotor=` key. Its sixteen bytes are those of the COM class identifier
the class once registered, kept because the `Locomotor=` values in rules
files carry them. The reader creates the object through that
registration, hands it the stream, checks that it consumed exactly the
recorded length, and only then lets it finish restoring itself, so a refused
record never reaches the map or a side table. A record that comes up short
or long fails the load with the object's type and offset in the debug log,
which is what a member added to one build and not the other looks like. A
record read where a locomotor belongs fails the load the same way when its
class is not one. A vector of objects is a 4-byte count followed by that
many records, all of the heap's own class; a record naming any other class
fails the load, since nothing else belongs in that heap. A locomotor nested
inside a unit's record is a record of its own. A count that the bytes
remaining in the content could not hold fails the load before anything is
allocated for it.

An object whose record fails is destroyed before the load fails. The pointer
slots it had registered are cleared first, since they still hold identities
rather than addresses, and the slots the records before it registered are
cleared the same way. Those earlier objects stay in their heaps, and the ones
that had finished loading have already taken their place in the map or a side
table. A failed load therefore leaves a partly built game that the caller has
to clear, not one it can carry on from.

Pointers are filled in once every record has been read. A pointer whose
identity no record announced fails the load at that point, with each such
pointer's slot type, record and source line in the debug log. The pointers
that did match are filled in and the unmatched ones stay null, so the caller
is left with the same kind of partly built game.

A character buffer travels as its text: a length and that many characters, and
a load clears the rest of the buffer. How much room a build keeps for a string
is its own business, so the file carries neither the capacity nor whatever the
memory held past the terminator. The text is at most one character shorter than
the buffer, so a loaded buffer is always terminated; a length that would fill it
outright fails the load, since the engine reads these buffers as C strings.

The body is what each class's `Serialize` produces, member by member, in host
byte order. It is not described here; the classes are the description.

The swizzle identity and every pointer member travel as four bytes. The save
numbers the objects it meets rather than writing the address one sat at, so
the body depends neither on the pointer width of the build that wrote it nor
on where the objects were in memory.

A pointer to the scratch cell that stands for every location outside the map
is saved as `0xFFFFFFFF`, and a load fills it in with that cell. The cell has
no record of its own; numbering starts at 1 and never reaches that value.

## Versions

Two numbers gate a save. The format version in the header says how to parse
the file, and a reader refuses a version above its own. The header flags are
gated the same way: a reader refuses a file with a flag bit it does not know,
so a later version can mark content it stores differently without moving the
format version. The internal version in the field table,
`PIDSI_INTERNAL_VER`, is `ExpectedGameVersion` in `code/saveload.cpp`, and a
save whose value differs from the running build's is neither offered to the
player nor loaded. The format version moves only when the layout in this
document changes.

`ExpectedGameVersion` contains the packed project version,
`major << 16 | minor << 8 | patch`, in its low three bytes and the serial
`GameVersionSerial` in its top byte, so it changes with every release and with
every raise of the serial:

- Raise the serial by one in a commit that changes what a `Serialize` function
  writes or what the simulation computes. Development builds of one version
  then refuse each other's saves instead of misreading them.
- Reset it to 0 in the commit that changes the project version number. The
  packed version changes in the same commit, so the internal versions of two
  different versions never match.

`tests/saveserial` hashes the text of every function whose parameter list
uses `SaveStreamClass` or whose name contains `Serialize`, of `Compute_CRC`,
`Compute_Game_CRC`, `Object_CRCs`, `Add_CRC`, `Put_All` and `Get_All`, and of
the `SERIALIZE_BIT` macro, leaving out `SaveFileClass::Serialize_Fields`,
which writes the field table that the format version covers. It fails when
one changes, apart from comments and whitespace, and its message gives the
serial and the file of recorded hashes to replace. The test cannot see a
member whose type changes in a header: that changes the layout without
changing any hashed text, so raise the serial for it by hand. The LAN lobby's
version range and `Build_Number` use the packed version alone, so builds whose
serials differ still meet in the lobby.

## What the reader refuses

`SaveFileClass::Read` and `Read_Fields` answer one of:

| Result | When |
| --- | --- |
| `RESULT_MISSING` | No file under that name |
| `RESULT_NOT_A_SAVE` | The first bytes are not the signature |
| `RESULT_UNSUPPORTED_VERSION` | A format version above the reader's, or a header flag it does not know |
| `RESULT_CORRUPT` | A length, checksum or compressed block that does not add up, including a truncated file, a forged block, a field table above 1 MiB, a content offset that does not follow the table, or a content length above 256 MiB |
| `RESULT_NO_MEMORY` | A file within those limits that the process cannot hold |

`Read` judges the header before it reads or allocates anything else, so a file
of any size costs the reader no more than the limits above allow, and
`Read_Fields` reads the header and the table only, so listing a folder never
allocates for a file's content.

`Load_Game` reads and checks the whole file before it tears down the running
game, so a refused file costs nothing.

A save written before this format is an OLE compound document, which begins
with a signature of its own, so the reader answers `RESULT_NOT_A_SAVE` and the
load dialog leaves the file out of its list. Nothing converts those files.

## Writing

`SaveFileClass::Write` builds the whole image in memory, writes it to the
target name with `.tmp` appended, flushes and closes it, and then moves it over
the target with `MoveFileExA` and `MOVEFILE_REPLACE_EXISTING`. A save
interrupted at any point leaves the previous file untouched under its name,
and at most a `.tmp` beside it, which the next successful save replaces.
The reader's limits bind the writer too: content above 256 MiB, a field above
64 KiB or a table above 1 MiB is refused with `RESULT_TOO_LARGE` before
anything is written, so a save this build writes is one it reads, and the
file on disk is left as it was.

## Checks

`tests/save` builds `code/savefile.cpp` against the vendored LZO library and
covers the round trip, the fields-only read, replacement of an existing file
and of a stale `.tmp`, and each refusal above, including a later version, an
unknown flag, a file cut at every boundary, a byte flipped in the header, the
table and the content, a field table above its limit, a gap before the
content, a block that ends before or expands past its declared length, and a
write above each limit that leaves the earlier save in place. It reads no game
data.
