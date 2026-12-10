cmake_minimum_required(VERSION 3.24)
project(estymacja CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Eigen pobiera się sam przy pierwszym uruchomieniu CMake.
# To biblioteka z samych nagłówków, więc wystarczy dodać ją do include.
include(FetchContent)
FetchContent_Declare(eigen
    URL https://gitlab.com/libeigen/eigen/-/archive/3.4.0/eigen-3.4.0.zip
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
    SOURCE_SUBDIR nie_buduj)   # nie chcemy budować testów Eigena
FetchContent_MakeAvailable(eigen)

add_executable(estymacja
    src/main.cpp
    src/points_io.cpp
    src/plane.cpp
    src/report.cpp
    src/transform.cpp
)
target_include_directories(estymacja SYSTEM PRIVATE ${eigen_SOURCE_DIR})

if(MSVC)
    target_compile_options(estymacja PRIVATE /utf-8)
endif()
if(MINGW)
    target_link_options(estymacja PRIVATE -static)  # exe działa bez dodatkowych DLL
endif()
