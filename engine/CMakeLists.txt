include_directories(${CMAKE_SOURCE_DIR}/engine/src ${CMAKE_SOURCE_DIR}/common)

file(GLOB_RECURSE ENGINE_SOURCES src/*.cpp src/*.hpp ../common/*.cpp ../common/*.hpp)

add_executable(cg-engine ${ENGINE_SOURCES})

find_package(OpenGL REQUIRED)
target_link_libraries(cg-engine PUBLIC ${OPENGL_LIBRARIES})
target_include_directories(cg-engine PUBLIC ${OPENGL_INCLUDE_DIR})

find_package(glfw3 CONFIG REQUIRED)
target_link_libraries(cg-engine PRIVATE glfw)

find_package(imgui CONFIG REQUIRED)
target_link_libraries(cg-engine PUBLIC imgui::imgui)

find_package(tinyfiledialogs CONFIG REQUIRED)
target_link_libraries(cg-engine PRIVATE tinyfiledialogs::tinyfiledialogs)

find_package(tinyxml2 CONFIG REQUIRED)
target_link_libraries(cg-engine PRIVATE tinyxml2::tinyxml2)

find_package(GLEW REQUIRED)
target_link_libraries(cg-engine PRIVATE GLEW::GLEW)

find_package(Stb REQUIRED)
target_include_directories(cg-engine PRIVATE ${Stb_INCLUDE_DIR})

find_package(DevIL REQUIRED)
target_link_libraries(cg-engine PRIVATE DevIL::IL DevIL::ILU DevIL::ILUT)
