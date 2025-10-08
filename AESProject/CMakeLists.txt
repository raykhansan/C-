cmake_minimum_required(VERSION 3.31)
project(AESProject)

set(CMAKE_CXX_STANDARD 20)

find_library(CRYPTOPP_LIBRARY cryptopp PATHS /opt/homebrew/lib)
include_directories(/opt/homebrew/include)

add_executable(AESProject

        crudAvl.cpp
)
target_link_libraries(AESProject ${CRYPTOPP_LIBRARY})

