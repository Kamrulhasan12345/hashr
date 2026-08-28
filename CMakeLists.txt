cmake_minimum_required(VERSION 3.15)
project(hashr CXX)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE ALL_SOURCES CONFIGURE_DEPENDS
  "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(hashr ${ALL_SOURCES})

target_include_directories(hashr PRIVATE
  "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
