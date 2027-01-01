# The [Powerups] line reader is compiled straight into the harness. It lives outside code/ so that
# the recursive glob building OpenTS cannot pick this target's entry point up.

opents_add_test(PowerupLineTest
    NAME powerupline
    SOURCES poweruplinetest.cpp
    ENGINE powerup.cpp
    DEFINITIONS WIN32 _WINDOWS _MBCS NOMINMAX
    DOCTEST
)
