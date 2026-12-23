cmake_minimum_required(VERSION 3.16)
project(hypergamy CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)
find_package(glfw3 QUIET)
if(glfw3_FOUND)
    set(GLFW_LINK glfw)
else()
    find_package(GLFW3 REQUIRED)
    set(GLFW_LINK ${GLFW3_LIBRARIES})
endif()

add_executable(hypergamy
    src/main.cpp
    src/scene.cpp
    src/draw.cpp
    src/camera.cpp
)

target_include_directories(hypergamy PRIVATE include)
target_link_libraries(hypergamy PRIVATE ${GLFW_LINK} OpenGL::GL OpenGL::GLU)
