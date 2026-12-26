cmake_minimum_required(VERSION 3.24)
project(Nova2D CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

include(FetchContent)
# Download the official SDL packages automatically
FetchContent_Declare(SDL3
  URL https://github.com/libsdl-org/SDL/releases/download/release-3.4.0/SDL3-devel-3.4.0-VC.zip
  URL_HASH SHA256=4489ba0070b8ce047b8717e4b71fa7e35ac71362e7a6bb2a90a7a27f624b3d5d
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(SDL3)
find_package(SDL3 CONFIG REQUIRED PATHS ${sdl3_SOURCE_DIR} NO_DEFAULT_PATH)
FetchContent_Declare(SDL3_image
  URL https://github.com/libsdl-org/SDL_image/releases/download/release-3.4.0/SDL3_image-devel-3.4.0-VC.zip
  URL_HASH SHA256=6448af4a2f112e6546ad3b56260750c601c02e65a1a937d8ed3e5f5cd9c1f568
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(SDL3_image)
find_package(SDL3_image CONFIG REQUIRED PATHS ${sdl3_image_SOURCE_DIR} NO_DEFAULT_PATH)
FetchContent_Declare(SDL3_ttf
  URL https://github.com/libsdl-org/SDL_ttf/releases/download/release-3.2.2/SDL3_ttf-devel-3.2.2-VC.zip
  URL_HASH SHA256=67805c5babfc49ca0c56882dc9b8cabbcdd1e6f9edde10ddac91ddb38f3afb8c
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(SDL3_ttf)
find_package(SDL3_ttf CONFIG REQUIRED PATHS ${sdl3_ttf_SOURCE_DIR} NO_DEFAULT_PATH)
FetchContent_Declare(SDL3_mixer
  URL https://github.com/libsdl-org/SDL_mixer/releases/download/release-3.2.6/SDL3_mixer-devel-3.2.6-VC.zip
  URL_HASH SHA256=d8cbb2326e21ef06659bf4966b5d5b10630680ffb2fe50ca87a92a4e1412fdb6
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(SDL3_mixer)
find_package(SDL3_mixer CONFIG REQUIRED PATHS ${sdl3_mixer_SOURCE_DIR} NO_DEFAULT_PATH)

# Your code includes <SDL3/SDL_image.h> etc, so provide those names
foreach(lib image ttf mixer)
  configure_file(${sdl3_${lib}_SOURCE_DIR}/include/SDL3_${lib}/SDL_${lib}.h
                 ${CMAKE_BINARY_DIR}/compat/SDL3/SDL_${lib}.h COPYONLY)
endforeach()

file(GLOB_RECURSE GAME_SOURCES CONFIGURE_DEPENDS Nova2D/src/*.cpp)
file(GLOB IMGUI_SOURCES Nova2D/libs/imgui/*.cpp)
add_executable(Nova2D ${GAME_SOURCES} ${IMGUI_SOURCES})
target_include_directories(Nova2D PRIVATE ${CMAKE_BINARY_DIR}/compat
  Nova2D/libs Nova2D/libs/lua Nova2D/libs/imgui)
target_link_libraries(Nova2D PRIVATE SDL3_image::SDL3_image SDL3_ttf::SDL3_ttf SDL3_mixer::SDL3_mixer SDL3::SDL3
  ${CMAKE_CURRENT_SOURCE_DIR}/Nova2D/libs/lua/liblua54.a)
if(MSVC)
  target_compile_options(Nova2D PRIVATE /bigobj)
else()
  target_compile_options(Nova2D PRIVATE -Wa,-mbig-obj)
endif()

# "cmake --install" makes a folder that anyone can run
install(TARGETS Nova2D RUNTIME DESTINATION .)
install(FILES $<TARGET_FILE:SDL3::SDL3> $<TARGET_FILE:SDL3_image::SDL3_image>
  $<TARGET_FILE:SDL3_ttf::SDL3_ttf>
  $<TARGET_FILE:SDL3_mixer::SDL3_mixer> Nova2D/lua54.dll DESTINATION .)
install(DIRECTORY Nova2D/assets DESTINATION .)
