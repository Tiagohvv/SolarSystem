cmake_minimum_required(VERSION 3.25)

project(cg-solar-system LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS on)

add_subdirectory(engine)
add_subdirectory(generator)

find_program(CLANG_FORMAT clang-format)
if(CLANG_FORMAT)
  file(GLOB_RECURSE ALL_SOURCE_FILES
    engine/**/*.cpp engine/**/*.hpp
    generator/**/*.cpp generator/**/*.hpp
    common/**/*.cpp common/**/*.hpp
  )
  add_custom_target(format
    COMMAND ${CLANG_FORMAT} -i --style=file ${ALL_SOURCE_FILES}
    COMMENT "Running clang-format"
  )
  add_custom_target(format-check
    COMMAND ${CLANG_FORMAT} --dry-run --Werror --style=file ${ALL_SOURCE_FILES}
    COMMENT "Checking clang-format"
  )
endif()
