# The line clipper is compiled together with the sources that xsurface.cpp needs.

opents_add_test(LineClip
    NAME lineclip
    SOURCES linecliptest.cpp
    ENGINE
        xsurface.cpp
        blit.cpp
        buff.cpp
        zbuffer.cpp
        abuffer.cpp
        _zbuffer.cpp
    INCLUDES ${CMAKE_CURRENT_SOURCE_DIR}
    DEFINITIONS WIN32 _WINDOWS _MBCS NOMINMAX
    DOCTEST
)
