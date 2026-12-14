# all: compile link

# compile:
# 	g++ -c main.cpp Game.h Game.cpp Player.h Player.cpp SwagBall.h SwagBall.cpp -I"C:/SFML_CB/include"

# link:
# 	g++ main.o Game.o Player.o SwagBall.o -o Game02 -L"C:/SFML_CB/lib" -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio

# clean:
# 	rm -f Game02 *.o

######################################################################################################
# create include folder manually -> mkdir include
# mkdir thirdparty
# git clone --branch 3.0.2 (or another version) --depth 1 https://github.com/SFML/SFML.git thirdparty/SFML

# mkdir build
# cd build/

# MINGW
# cmake -G "MinGW Makefiles" ..
# cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug ..
# cmake -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Debug .. --debug-output -----> mingw32-make VERBOSE=1

# MSVC
# cmake -S . -B build -G "Visual Studio 18 2026" -A x64
# cmake --build build --config Debug
# cmake --build build --config Release
#######################################################################################################

cmake_minimum_required(VERSION 3.16)

project(SFML_setup VERSION 1.0  LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Release>:Release>")
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

################ SFML via FetchContent ################
# include(FetchContent)

# FetchContent_Declare(
#     SFML
#     GIT_REPOSITORY https://github.com/SFML/SFML.git
#     GIT_TAG 3.0.2
#     GIT_SHALLOW ON
#     EXCLUDE_FROM_ALL
#     SYSTEM
# )
# # set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
# FetchContent_MakeAvailable(SFML)
#######################################################

# SFML add_directory
Set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build shared libraries" FORCE)
Set(SFML_STATIC_LIBRARIES ON CACHE BOOL "Build SFML static libraries" FORCE)

add_subdirectory(thirdparty/SFML EXCLUDE_FROM_ALL)


include_directories(${PROJECT_SOURCE_DIR}/include)

file(GLOB_RECURSE CPP_SOURCES ${PROJECT_SOURCE_DIR}/src/*.cpp)

set(SOURCES ${CPP_SOURCES})

add_executable(${PROJECT_NAME} ${SOURCES})

target_compile_features(${PROJECT_NAME} PRIVATE cxx_std_17)

target_link_libraries(${PROJECT_NAME}
    PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
    SFML::Audio
)

add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
)
