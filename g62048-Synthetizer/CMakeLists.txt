cmake_minimum_required(VERSION 3.30)
project(synth)
set(CMAKE_CXX_STANDARD 23)

# Define the location of the header files
include_directories(
        "${CMAKE_SOURCE_DIR}/include"
        "libraries/imgui/backends"
        "libraries/imgui"
        "libraries/sdl/include"
        "libraries/portaudio/include"
)

# Define source files
set(SOURCES
        src/main.cpp
        src/ui/MainWindow.cpp
        src/audio/AudioGenerator.cpp
        src/audio/Oscillator.cpp
        src/audio/Envelope.cpp
        src/audio/Filter.cpp
        src/audio/Delay.cpp

        libraries/imgui/imgui.cpp
        libraries/imgui/imgui_demo.cpp
        libraries/imgui/imgui_draw.cpp
        libraries/imgui/imgui_widgets.cpp
        libraries/imgui/imgui_tables.cpp
        libraries/imgui/backends/imgui_impl_sdl3.cpp
        libraries/imgui/backends/imgui_impl_sdlrenderer3.cpp
)

add_executable(synth ${SOURCES})

# Platform-specific configurations
if (APPLE)
    target_link_libraries(synth PRIVATE
            "${CMAKE_SOURCE_DIR}/libraries/sdl/lib/macos/SDL3.framework"
            "-framework CoreFoundation" "-framework CoreFoundation"
            "-framework AudioToolbox"
            "-framework CoreAudio"
            "-framework Carbon" "${CMAKE_SOURCE_DIR}/libraries/portaudio/lib/macos/libportaudio.a")
elseif (WIN32)
    target_link_libraries(synth PRIVATE
            "${CMAKE_SOURCE_DIR}/libraries/sdl/lib/win32/sdl3.dll"
            "${CMAKE_SOURCE_DIR}/libraries/portaudio/lib/win32/portaudio_x64.dll"
    )
    # Post-build command to copy the DLLs
    add_custom_command(TARGET synth POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/libraries/sdl/lib/win32/sdl3.dll"
            "$<TARGET_FILE_DIR:synth>"
    )
    add_custom_command(TARGET synth POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${CMAKE_CURRENT_SOURCE_DIR}/libraries/portaudio/lib/win32/portaudio_x64.dll"
            "$<TARGET_FILE_DIR:synth>"
    )
elseif (UNIX)
    target_link_libraries(synth PRIVATE
            "-ldl"
            "-ljack"
            "${CMAKE_SOURCE_DIR}/libraries/sdl/lib/linux-x86_64/libSDL3.a"
            "${CMAKE_SOURCE_DIR}/libraries/portaudio/lib/linux-x86_64/libportaudio.a"
    )
endif()