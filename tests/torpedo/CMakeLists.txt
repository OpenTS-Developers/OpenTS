# The torpedo rules are header-only, so the harness compiles nothing from code/.

opents_add_test(TorpedoTest
    NAME torpedo
    SOURCES torpedotest.cpp
    DEFINITIONS WIN32 _WINDOWS _MBCS NOMINMAX
    DOCTEST
)
