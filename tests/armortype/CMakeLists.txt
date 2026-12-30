# The armor types and the per-armor warhead values are compiled straight into the harness with the
# INI reader and the save stream. It lives outside code/ so that the recursive glob building OpenTS cannot pick this
# target's entry point up.

opents_add_test(ArmorTypeTest
    NAME armortype
    SOURCES armortypetest.cpp
    ENGINE
        armortype.cpp
        abstract.cpp
        abstype.cpp
        classids.cpp
        savestream.cpp
        swizzle.cpp
        ini.cpp
        utf8.cpp
        dbgprint.cpp
        b64pipe.cpp
        b64straw.cpp
        base64.cpp
        buff.cpp
        crc.cpp
        cstraw.cpp
        int.cpp
        mpmath.cpp
        pipe.cpp
        pk.cpp
        straw.cpp
        trim.cpp
        xpipe.cpp
        xstraw.cpp
    INCLUDES ${OPENTS_GENERATED_DIR}
    DEFINITIONS WIN32 _WINDOWS _MBCS NOMINMAX
    FLOAT
    STAMP
    DOCTEST
)
