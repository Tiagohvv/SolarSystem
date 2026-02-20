include_directories(../common)

add_executable(cg-generator src/main.cpp src/Generator.cpp)

find_package(tinyxml2 CONFIG REQUIRED)
target_link_libraries(cg-generator PRIVATE tinyxml2::tinyxml2)




