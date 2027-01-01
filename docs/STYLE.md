# Style

OpenTS follows the style of Westwood's code, as in the source releases of Electronic Arts. Old and new code then look the same, and it is easier to compare them with the original. If this guide doesn't mention something, do it like the rest of the file.

## Changing existing code

- Only format lines that you change, with the `.clang-format` file of the repository. It doesn't break or join comments.
- Put formatting and renaming into a separate change, not together with a change in behavior.
- Keep the layout and the names of old code.
- Don't rename placeholders such as `func_XXXXXX`, `field_XXX` and `entry_XX` until you know what they are.

## New code

The old game objects belong to one deep class hierarchy. OpenTS is moving step by step toward an entity-component architecture, without a complete rewrite. New code, and code that you largely rewrite, should make this easier:

- Put new state into a separate class or struct instead of adding another level of inheritance.
- Separate data from the code that works with it.
- Don't connect new code to the existing classes more than necessary.

## Language and ownership

Use C++20 for new code and for code that you largely rewrite. Modernize other old code only where you change it anyway. Prefer:

- RAII and the smart pointers and containers of the standard library
- `nullptr`, `override` and `enum class`
- variables that are initialized where they are declared
- interfaces that the compiler can check

Be careful when you change a type or who owns an object if it is saved, sent over the network, part of a COM interface or used by the simulation. Find out first who depends on its size and layout. Use types with a fixed size, such as `uint32_t`, where the size matters.

Outside of `code/audio` and `code/ui`, call `sin`, `cos`, `tan`, `asin`, `acos`, `atan`, `atan2`, `pow` and `log` through `DetMath` in `code/detmath.h`, not from `<cmath>`. The functions in `<cmath>` give different results in Win32 and x64 builds for some values, and a match between the two would go out of sync. This also applies to functions such as `exp` and `hypot`, but `DetMath` doesn't have them yet, so add them before the simulation uses them. `std::sqrt` is safe.

## Formatting

- Files are UTF-8 without a byte order mark. In C++ strings, write characters outside of ASCII as escapes. In resource scripts, write them directly.
- Indent and align with tabs, shown as four columns.
- Leave two blank lines between functions.
- Put spaces on both sides of `*` and `&` in declarations: `TechnoClass * target`, `SaveStreamClass & stream`.
- Put `const` to the right of what it belongs to: `char const * name`, `CellClass const & cell`, `int Fetch_ID(void) const`.
- In `.cpp` files that use the old precompiled header, include `code/always.h` first.
- After it come the other `.h` files of the project, then its `.hh` files, then the headers of the system and the standard library. `clang-format` sorts them like this.

## Naming

- Classes use PascalCase and mostly end in `Class` or `TypeClass`.
- Functions are written `Like_This`.
- Constants and enum values are in capitals, with a prefix for their part of the engine. The values of an `enum class` don't repeat its name: `ResultCode::OK`.
- Don't use the prefix `m_` in old classes.
- Don't rename anything that other programs or files use, unless you handle the old name as well.

## Files

- Each enum or group of definitions normally has its own `.hh` file. A file that needs only an enum can then include this small file instead of a class header and everything that the class header includes, which makes compiling faster. Don't put static initialization or inline functions that are more than trivial into a new `.hh` file.
- Global variables and their initialization are in files that start with an underscore, such as `_rules.cpp`.

[History](HISTORY.md#names-and-files) tells where these two conventions come from.

## Comments and notices

[Comments](../code/AGENTS.md#comments) has the rules for comments. Don't change the old file headers and legal notices, and don't add lists of functions to them.
