# DirType comes from face.h, which is header only, so the harness needs no engine source of its own.

opents_add_test(DetMath
    NAME detmath
    SOURCES detmath.cpp
    LIBRARIES muslmath
    DEFINITIONS WIN32 _WINDOWS _MBCS
    FLOAT
    DOCTEST
)
