# RLE_Blit and the buffers it reaches are compiled straight into the harness. It lives outside
# code/ so that the recursive glob building OpenTS cannot pick this target's entry point up.

opents_add_test(RLEZShape
    NAME rlezshape
    SOURCES rlezshapetest.cpp
    ENGINE
        zbuffer.cpp
        abuffer.cpp
        xsurface.cpp
        blit.cpp
        depthshape.cpp
        buff.cpp
        _zbuffer.cpp
    INCLUDES ${CMAKE_CURRENT_SOURCE_DIR}
    DEFINITIONS WIN32 _WINDOWS _MBCS NOMINMAX
    DOCTEST
)
