# The name lookup is header-only, so the harness compiles nothing from code/.

opents_add_test(ProdQueueNameTest
    NAME prodqueuename
    SOURCES prodqueuenametest.cpp
    DEFINITIONS WIN32 _WINDOWS _MBCS NOMINMAX
    DOCTEST
)
