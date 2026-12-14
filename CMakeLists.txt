cmake_minimum_required(VERSION 3.10)

project(application)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#défaut en Release (-O2) si non précisé
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O2 -DNDEBUG")

set(SRCS
    src/main.cpp
    src/CodeGenerator.cpp
    src/Sauvgarde.cpp
    src/Animation.cpp
    src/Managers/SceneManager.cpp
    src/Managers/ShaderManager.cpp
    src/Managers/MaterialManager.cpp
    src/Managers/ModelManager.cpp
    src/Noeuds/SceneNode.cpp
    src/Noeuds/SceneNode_Cube.cpp
    src/Noeuds/SceneNode_Camera.cpp
    src/Noeuds/SceneNode_Camera2D.cpp
    src/Noeuds/SceneNode_Sphere.cpp
    src/Noeuds/SceneNode_Cylindre.cpp
    src/Noeuds/SceneNode_Cone.cpp
    src/Noeuds/SceneNode_Plan.cpp
    src/Noeuds/SceneNode_Model.cpp
    src/Noeuds/LightNode.cpp
    src/Noeuds/LumiereOmbreNode.cpp
    src/Noeuds/SoleilNode.cpp
    src/Noeuds/SpotNode.cpp
    src/Noeuds/AreaLightNode.cpp
    src/Interface.cpp
    src/tinyfiledialogs.c
    lib/rlImGui/rlImGui.cpp
    lib/imgui/imgui.cpp
    lib/imgui/imgui_demo.cpp
    lib/imgui/imgui_draw.cpp
    lib/imgui/imgui_tables.cpp
    lib/imgui/imgui_widgets.cpp
    lib/imgui/ImGuizmo.cpp
    lib/imgui/ImSequencer.cpp
    lib/imgui/ImGuiFileDialog.cpp

)

add_executable(application ${SRCS})

set(CMAKE_BUILD_TYPE Debug CACHE STRING "" FORCE)
#target_compile_options(application PRIVATE -g -O0)# changer en 02 ? 

# Warnings uniquement sur les fichiers (src/), pas lib/
set(MES_SRCS ${SRCS})
list(FILTER MES_SRCS INCLUDE REGEX "^src/")
set_source_files_properties(${MES_SRCS} PROPERTIES
    COMPILE_OPTIONS "-Wall;-Wextra;-Werror=return-type;-Wno-missing-field-initializers;-Wno-unused-parameter"
)
# tinyfiledialogs.c est dans src/ mais c'est une lib importé donc je coupe ses warnings
set_source_files_properties(src/tinyfiledialogs.c PROPERTIES COMPILE_OPTIONS "-w")
target_include_directories(application SYSTEM PRIVATE
    lib/imgui
    lib/raylib
    lib/rlImGui
)

if(WIN32)
    # Conf WINDOWS statique (nécessite le compilateur MinGW / w64devkit)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++")
    target_link_libraries(application PRIVATE
        ${CMAKE_SOURCE_DIR}/lib/raylib/libraylib.a
        opengl32
        gdi32
        winmm
        comdlg32
        ole32
        uuid
        shell32
    )
elseif(APPLE)
    execute_process(
        COMMAND brew --prefix
        OUTPUT_VARIABLE HOMEBREW_PREFIX
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )

    # Recherche prioritaire de l'archive statique libraylib.a
    find_library(RAYLIB_STATIC libraylib.a
        HINTS "${HOMEBREW_PREFIX}/opt/raylib/lib" "${HOMEBREW_PREFIX}/lib"
    )

    if(RAYLIB_STATIC)
        target_include_directories(application SYSTEM PRIVATE "${HOMEBREW_PREFIX}/include")
        target_link_libraries(application PRIVATE
            "${RAYLIB_STATIC}"
            "-framework Cocoa"
            "-framework IOKit"
            "-framework CoreVideo"
            "-framework OpenGL"
        )
    else()
        if(HOMEBREW_PREFIX)
            list(APPEND CMAKE_PREFIX_PATH "${HOMEBREW_PREFIX}")
        endif()
        find_package(raylib REQUIRED)
        target_link_libraries(application PRIVATE raylib)
    endif()
 
    find_package(raylib REQUIRED)
 
    target_link_libraries(application PRIVATE raylib)
else()
    #conf LINUX (dynamique)
    target_link_libraries(application PRIVATE
        raylib
        GL
        m
        pthread
        dl
        rt
        X11
    )
endif()