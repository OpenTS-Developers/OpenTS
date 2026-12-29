# The aircraft spawner's decisions run against a host that stands in for the map. The harness lives
# outside code/ so that the recursive glob building OpenTS cannot pick this target's entry point up.

opents_add_test(AircraftSpawnerTest
    NAME aircraftspawner
    SOURCES aircraftspawnertest.cpp
    ENGINE aircraftspawner.cpp
    DEFINITIONS WIN32 _WINDOWS _MBCS NOMINMAX
    DOCTEST
)
