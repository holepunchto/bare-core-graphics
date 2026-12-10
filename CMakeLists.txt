cmake_minimum_required(VERSION 4.0)

find_package(cmake-bare REQUIRED PATHS node_modules/cmake-bare)

project(bare_core_graphics C OBJC)

add_bare_module(bare_core_graphics)

target_sources(
  ${bare_core_graphics}
  PRIVATE
    binding.m
)

target_include_directories(
  ${bare_core_graphics}
  PRIVATE
    node_modules/bare-foundation-registry/lib
)

target_link_libraries(
  ${bare_core_graphics}
  PUBLIC
    "-framework CoreGraphics"
)
