cmake_minimum_required(VERSION 3.20)
project(rainbow-opengl-c C)

include(FetchContent)

if(EMSCRIPTEN)
    add_executable(weaveffi rainbow.c)
    target_include_directories(weaveffi PRIVATE ${CMAKE_SOURCE_DIR})
    target_link_libraries(weaveffi PRIVATE GL)
    set_target_properties(weaveffi PROPERTIES SUFFIX ".js")
    target_link_options(weaveffi PRIVATE
        --no-entry
        # Only malloc, free, and HEAPU8 need to be marked as exported.
        -sEXPORTED_FUNCTIONS=_malloc,_free
        -sEXPORTED_RUNTIME_METHODS=HEAPU8
        # Needed if the WASM file is external and using a bundler.
        -sINCOMING_MODULE_JS_API=locateFile
        -sSTRICT=1
        -sMODULARIZE=1
        # Creates the file as an ES6 module.
        -sEXPORT_ES6=1
        -sSINGLE_FILE=1
        -sENVIRONMENT=web
    )
else()
    # Native: OpenGL 3.3 context via glheadless.h (single-header, no dependencies).
    FetchContent_Declare(
        glheadless_h
        URL https://raw.githubusercontent.com/ariankordi/GLHeadless/refs/tags/v1.0.0/glheadless.h
        DOWNLOAD_NAME glheadless.h
        DOWNLOAD_NO_EXTRACT ON
    )
    FetchContent_MakeAvailable(glheadless_h)

    add_library(weaveffi SHARED rainbow.c)
    target_include_directories(weaveffi PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${glheadless_h_SOURCE_DIR}
    )

    # macOS (CGL) and Windows (opengl32) require an explicit GL link.
    # On Linux, glheadless.h finds and loads libEGL.so at runtime — no link needed.
    if(APPLE OR NOT UNIX)
        find_package(OpenGL REQUIRED)
        target_link_libraries(weaveffi PRIVATE OpenGL::GL)
    endif()
endif()
