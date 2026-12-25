#
# ---------------------------------------------------------
# bgfx (rendering backend)
# ---------------------------------------------------------
#
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/bgfx.cmake/CMakeLists.txt")
    message(FATAL_ERROR
        "thirdparty/bgfx.cmake is empty. Fetch the submodules with:\n"
        "  git submodule update --init --recursive")
endif()

# bgfx builds shader and texture tools by default; the engine ships neither.
set(BGFX_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
set(BGFX_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BGFX_INSTALL OFF CACHE BOOL "" FORCE)
set(BGFX_CONFIG_RENDERER_WEBGPU OFF CACHE BOOL "" FORCE)

# The engine links the static CRT, so its dependencies must agree.
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

# Declare bgfx.cmake's pinned dependencies first so that the declarations here, which
# apply thirdparty/patches/<dependency>-*.patch, take precedence. Sources supplied
# through BGFX_DIR, BX_DIR or BIMG_DIR are used unpatched.
include(FetchContent)
find_package(Git REQUIRED)
file(READ "${CMAKE_CURRENT_SOURCE_DIR}/bgfx.cmake/CMakeLists.txt" OPENTS_BGFX_CMAKE_LISTS)
foreach(dependency bx bimg bgfx)
    string(REGEX MATCH
        "FetchContent_Declare\\([ \t\r\n]*${dependency}[ \t\r\n]+GIT_REPOSITORY[ \t\r\n]+([^ \t\r\n)]+)[ \t\r\n]+GIT_TAG[ \t\r\n]+([0-9a-f]+)"
        declaration "${OPENTS_BGFX_CMAKE_LISTS}")
    if(NOT declaration)
        message(FATAL_ERROR "No pinned ${dependency} declaration found in thirdparty/bgfx.cmake/CMakeLists.txt")
    endif()
    set(repository "${CMAKE_MATCH_1}")
    set(tag "${CMAKE_MATCH_2}")

    file(GLOB patches "${CMAKE_CURRENT_SOURCE_DIR}/patches/${dependency}-*.patch")
    set(patch_hashes "")
    foreach(patch IN LISTS patches)
        file(SHA256 "${patch}" patch_hash)
        string(APPEND patch_hashes "${patch_hash}")
    endforeach()
    string(SHA256 patch_hash "${patch_hashes}")

    FetchContent_Declare(${dependency}
        GIT_REPOSITORY "${repository}"
        GIT_TAG "${tag}"
        PATCH_COMMAND "${CMAKE_COMMAND}"
            "-DGIT_EXECUTABLE=${GIT_EXECUTABLE}"
            "-DPATCH_DIR=${CMAKE_CURRENT_SOURCE_DIR}/patches"
            "-DDEPENDENCY=${dependency}"
            "-DPATCH_HASH=${patch_hash}"
            -P "${CMAKE_CURRENT_SOURCE_DIR}/apply-patches.cmake"
        UPDATE_DISCONNECTED TRUE
    )
endforeach()

add_subdirectory(bgfx.cmake)

foreach(dependency BGFX BX BIMG)
    get_directory_property(OPENTS_${dependency}_DIR DIRECTORY bgfx.cmake DEFINITION ${dependency}_DIR)
    set(OPENTS_${dependency}_DIR "${OPENTS_${dependency}_DIR}" PARENT_SCOPE)
endforeach()

set(MINIZ_ROOT "${OPENTS_BIMG_DIR}/3rdparty/tinyexr/deps")
add_library(opents_miniz STATIC "${MINIZ_ROOT}/miniz/miniz.c")
target_include_directories(opents_miniz PUBLIC "${MINIZ_ROOT}")

# These libraries support the disabled texture tools and are not linked into OpenTS.
set_target_properties(bimg_decode bimg_encode PROPERTIES EXCLUDE_FROM_ALL TRUE)

if(OPENTS_EXPERIMENTAL_CLANG_CL AND CMAKE_SIZEOF_VOID_P EQUAL 4)
    # bx treats Clang with the MSVC CRT like a non-x86 compiler and erases
    # __stdcall. Restore it before Windows declarations are parsed.
    foreach(target bx bimg bgfx)
        target_compile_options(${target} PRIVATE
            "$<$<COMPILE_LANGUAGE:CXX>:/FI${PROJECT_SOURCE_DIR}/thirdparty/bx-clang-compat.h>"
        )
    endforeach()

    # The ASTC encoder selects a 64-bit popcount intrinsic when SSE4.2 is enabled,
    # but that intrinsic is unavailable for the Win32 target. Its SSE2 path is portable.
    target_compile_definitions(bimg PRIVATE ASTCENC_POPCNT=0 ASTCENC_SSE=20)
endif()

#
# ---------------------------------------------------------
# miniaudio (audio device, resampling, decoders)
# ---------------------------------------------------------
#
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/miniaudio/miniaudio.h")
    message(FATAL_ERROR
        "thirdparty/miniaudio is empty. Fetch the submodules with:\n"
        "  git submodule update --init --recursive")
endif()

# The library is built here rather than through its own CMakeLists.txt, which applies
# the MA_NO_* options privately; consumers of miniaudio.h must see the same set or the
# structures they share with the implementation change layout.
add_library(miniaudio STATIC "${CMAKE_CURRENT_SOURCE_DIR}/miniaudio-impl.c")
target_include_directories(miniaudio PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/miniaudio")

# Only the device layer, the resampler, and the decoders are used. The engine, node
# graph, and resource manager are left out along with generation and encoding.
target_compile_definitions(miniaudio PUBLIC
    MA_NO_ENGINE
    MA_NO_NODE_GRAPH
    MA_NO_RESOURCE_MANAGER
    MA_NO_GENERATION
    MA_NO_ENCODING
)

if(WIN32)
    # Backends are loaded at run time, so no import library is needed for them.
    target_compile_definitions(miniaudio PUBLIC
        MA_ENABLE_ONLY_SPECIFIC_BACKENDS
        MA_ENABLE_WASAPI
        MA_ENABLE_DSOUND
        MA_ENABLE_WINMM
        MA_ENABLE_NULL
    )
endif()

if(MSVC)
    # Match the engine's floating-point model so the resampler behaves the same in both.
    target_compile_options(miniaudio PRIVATE /arch:SSE2 /fp:precise)
endif()

#
# ---------------------------------------------------------
# LZO (LZO1X compression for saves, maps, and network blocks)
# ---------------------------------------------------------
#
# A vendored copy rather than a submodule; docs/BUILDING.md records why. It holds the three
# LZO1X-1 sources the engine calls and every header they reach.
#
# The library is built here rather than through its own CMakeLists.txt, which asks for
# compatibility with CMake 3.0 and is refused outright by CMake 4, and which also builds
# the test drivers and install rules that the engine does not ship.
file(GLOB LZO_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/lzo/src/*.c")
add_library(lzo STATIC ${LZO_SOURCES})

# LZO reads a generated config.h only when LZO_HAVE_CONFIG_H is defined, and probes the
# target with its own preprocessor tests otherwise. Leaving it undefined keeps the
# vendored tree free of a configure step.
target_include_directories(lzo
    PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/lzo/include"
    PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/lzo/src"
)

#
# ---------------------------------------------------------
# musl math (sin, cos, atan2 and the rest for the simulation)
# ---------------------------------------------------------
#
# A vendored copy of musl's math sources; docs/BUILDING.md records why. The C runtimes of
# the Win32 and x64 builds round some results differently, which desyncs a match between
# them, so the engine calls these through code/detmath.h instead. The shim directory stands
# in for musl's internal headers and comes first, so the sources never see the runtime's
# <math.h>.
file(GLOB MUSL_MATH_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/musl/src/math/*.c")
add_library(muslmath STATIC ${MUSL_MATH_SOURCES})
target_include_directories(muslmath PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/musl/shim"
    "${CMAKE_CURRENT_SOURCE_DIR}/musl/src/math"
)

# Fusing a multiply and an add changes the rounding, so it is never allowed here. clang-cl
# ignores -ffp-contract=off unless it is passed through /clang:.
target_compile_options(muslmath PRIVATE
    $<$<C_COMPILER_ID:MSVC>:/fp:precise /W0>
    $<$<AND:$<C_COMPILER_ID:Clang>,$<STREQUAL:${CMAKE_C_COMPILER_FRONTEND_VARIANT},MSVC>>:/clang:-ffp-contract=off -w>
    $<$<AND:$<C_COMPILER_ID:Clang>,$<NOT:$<STREQUAL:${CMAKE_C_COMPILER_FRONTEND_VARIANT},MSVC>>>:-ffp-contract=off -w>
)

#
# ---------------------------------------------------------
# FreeType (font rasterization for RmlUi)
# ---------------------------------------------------------
#
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/freetype/CMakeLists.txt")
    message(FATAL_ERROR
        "thirdparty/freetype is empty. Fetch the submodules with:\n"
        "  git submodule update --init --recursive")
endif()

# RmlUi defaults to shared libraries; the engine links every dependency statically.
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

# Only TrueType rasterization is needed. The gzip module uses FreeType's bundled zlib rather
# than a system one; every other optional decoder and shaper is left out.
set(FT_DISABLE_ZLIB ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BZIP2 ON CACHE BOOL "" FORCE)
set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
set(FT_DISABLE_HARFBUZZ ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)
set(SKIP_INSTALL_ALL ON CACHE BOOL "" FORCE)

add_subdirectory(freetype)

# RmlUi looks for the target that FindFreetype would create. FreeType's tree exports
# that name for installed consumers but never defines it inside a build tree.
add_library(Freetype::Freetype ALIAS freetype)

#
# ---------------------------------------------------------
# RmlUi (user interface documents)
# ---------------------------------------------------------
#
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/RmlUi/CMakeLists.txt")
    message(FATAL_ERROR
        "thirdparty/RmlUi is empty. Fetch the submodules with:\n"
        "  git submodule update --init --recursive")
endif()

set(RMLUI_FONT_ENGINE "freetype" CACHE STRING "" FORCE)
set(RMLUI_SAMPLES OFF CACHE BOOL "" FORCE)
set(RMLUI_LUA_BINDINGS OFF CACHE BOOL "" FORCE)
set(RMLUI_LOTTIE_PLUGIN OFF CACHE BOOL "" FORCE)
set(RMLUI_SVG_PLUGIN OFF CACHE BOOL "" FORCE)
set(RMLUI_TRACY_PROFILING OFF CACHE BOOL "" FORCE)

# The vendored FreeType above satisfies RmlUi's dependency check; this keeps a FreeType
# installed on the build machine from being used instead.
set(CMAKE_DISABLE_FIND_PACKAGE_Freetype ON)

add_subdirectory(RmlUi)

#
# ---------------------------------------------------------
# Dear ImGui (developer overlays)
# ---------------------------------------------------------
#
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui.h")
    message(FATAL_ERROR
        "thirdparty/imgui is empty. Fetch the submodules with:\n"
        "  git submodule update --init --recursive")
endif()

# ImGui ships no build files. Only the core is compiled; the platform and renderer
# adapters are the engine's own.
add_library(imgui STATIC
    "${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_demo.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_draw.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_tables.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/imgui/imgui_widgets.cpp"
)
target_include_directories(imgui PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/imgui")

# Configuration macros change the layout of ImGui structures, so consumers must see the
# same set as the implementation.
target_compile_definitions(imgui PUBLIC IMGUI_DISABLE_OBSOLETE_FUNCTIONS)

#
# ---------------------------------------------------------
# SDL (window, events, and input)
# ---------------------------------------------------------
#
if(NOT EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/SDL/CMakeLists.txt")
    message(FATAL_ERROR
        "thirdparty/SDL is empty. Fetch the submodules with:\n"
        "  git submodule update --init --recursive")
endif()

set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SDL_INSTALL OFF CACHE BOOL "" FORCE)

# Only the window, its events, and the keyboard and mouse are used. miniaudio plays the
# sound and bgfx creates its own rendering contexts on the window.
set(SDL_VIDEO ON CACHE BOOL "" FORCE)
foreach(subsystem AUDIO GPU RENDER CAMERA JOYSTICK HAPTIC HIDAPI POWER SENSOR DIALOG TRAY)
    set(SDL_${subsystem} OFF CACHE BOOL "" FORCE)
endforeach()
set(SDL_OPENGL OFF CACHE BOOL "" FORCE)
set(SDL_OPENGLES OFF CACHE BOOL "" FORCE)
set(SDL_VULKAN OFF CACHE BOOL "" FORCE)
set(SDL_OFFSCREEN OFF CACHE BOOL "" FORCE)

add_subdirectory(SDL)


#
# ---------------------------------------------------------
# Solution layout
# ---------------------------------------------------------
#

# Files a directory's targets, and those of every directory below it, under one solution
# folder. A target that already names a folder keeps it as a subfolder of that one, so the
# grouping bgfx gives its own targets survives.
function(opents_set_solution_folder directory folder)
    get_property(targets DIRECTORY "${directory}" PROPERTY BUILDSYSTEM_TARGETS)
    foreach(target IN LISTS targets)
        get_target_property(current ${target} FOLDER)
        if(current)
            set_target_properties(${target} PROPERTIES FOLDER "${folder}/${current}")
        else()
            set_target_properties(${target} PROPERTIES FOLDER "${folder}")
        endif()
    endforeach()

    get_property(subdirectories DIRECTORY "${directory}" PROPERTY SUBDIRECTORIES)
    foreach(subdirectory IN LISTS subdirectories)
        opents_set_solution_folder("${subdirectory}" "${folder}")
    endforeach()
endfunction()

opents_set_solution_folder("${CMAKE_CURRENT_SOURCE_DIR}" "Thirdparty")
