# Restores a fetched dependency to its pinned commit and applies the
# PATCH_DIR/DEPENDENCY-*.patch files to it. Run as the FetchContent patch step,
# inside the dependency's source directory. The patches go through the index,
# so they apply whatever line endings the checkout uses.

file(GLOB patches "${PATCH_DIR}/${DEPENDENCY}-*.patch")
list(SORT patches)

set(commands "reset\;--quiet\;--hard")
if(patches)
    string(REPLACE ";" "\;" patch_args "${patches}")
    list(APPEND commands "apply\;--cached\;${patch_args}" "checkout\;--\;.")
endif()

foreach(command IN LISTS commands)
    execute_process(
        COMMAND "${GIT_EXECUTABLE}" ${command}
        RESULT_VARIABLE result
        ERROR_VARIABLE error
    )
    if(NOT result EQUAL 0)
        message(FATAL_ERROR "git ${command} failed for ${DEPENDENCY}:\n${error}")
    endif()
endforeach()
