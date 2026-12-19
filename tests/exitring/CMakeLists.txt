# The footprint ring helpers are header-only, so the harness compiles nothing from code/.

opents_add_test(ExitRingTest
    NAME exitring
    SOURCES exitringtest.cpp
    DEFINITIONS WIN32 _WINDOWS _MBCS NOMINMAX
    DOCTEST
)
