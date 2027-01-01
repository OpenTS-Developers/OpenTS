# The statistics of a house are compiled straight into the harness with the
# save stream. The entry point stays here so that the recursive glob building OpenTS cannot pick it
# up.

opents_add_test(HouseStats
    NAME housestats
    SOURCES housestatstest.cpp
    ENGINE
        counter.cpp
        housestats.cpp
        savestream.cpp
        swizzle.cpp
        dbgprint.cpp
    INCLUDES ${OPENTS_GENERATED_DIR}
    DEFINITIONS WIN32 _WINDOWS _MBCS NOMINMAX
    STAMP
    DOCTEST
)
