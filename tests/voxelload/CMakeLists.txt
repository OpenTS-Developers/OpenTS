# The model loader is compiled straight into the harness, which reads its models from memory.

opents_add_test(VoxelLoadTest
    NAME voxelload
    SOURCES voxelloadtest.cpp
    ENGINE
        voxeldata.cpp
        voxlib.cpp
        motlib.cpp
        matrix3d.cpp
        ramfile.cpp
    LIBRARIES muslmath
    DEFINITIONS WIN32 _WINDOWS _MBCS
    FLOAT
    DOCTEST
)
