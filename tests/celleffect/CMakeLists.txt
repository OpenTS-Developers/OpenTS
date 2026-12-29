# The cell effect rules are header-only, so the harness compiles nothing from code/.

opents_add_test(CellEffectTest
    NAME celleffect
    SOURCES celleffecttest.cpp
    INCLUDES ${OPENTS_GENERATED_DIR}
    DEFINITIONS WIN32 _WINDOWS _MBCS NOMINMAX
    FLOAT
    DOCTEST
)
