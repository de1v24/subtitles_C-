cmake_minimum_required(VERSION 3.29)
project(se_cpp_prog_subtitles_de1v24)

set(CMAKE_CXX_STANDARD 23)

add_subdirectory(googletest)

add_executable(main
        include/ass.h
        include/sami.h
        include/subrip.h
        include/subtitle.h
        include/subtitle_time.h
        include/webvtt.h
        src/ass.cpp
        src/sami.cpp
        src/subrip.cpp
        src/subtitle.cpp
        src/time.cpp
        src/webvtt.cpp
        src/main.cpp
)

add_executable(tests
        include/ass.h
        include/sami.h
        include/subrip.h
        include/subtitle_time.h
        include/webvtt.h
        src/ass.cpp
        src/sami.cpp
        src/subrip.cpp
        src/subtitle.cpp
        src/time.cpp
        src/webvtt.cpp
        test/tests.cpp
)

include_directories(include)

target_link_libraries(tests gtest)