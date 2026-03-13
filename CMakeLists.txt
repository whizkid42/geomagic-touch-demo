cmake_minimum_required(VERSION 3.10)

project(GeomagicTouchDemo)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

include_directories(${OPENGL_INCLUDE_DIRS} ${GLUT_INCLUDE_DIRS})

add_executable(demo src/main.cpp)

target_link_libraries(demo
    HD
    HDU
    ${OPENGL_LIBRARIES}
    ${GLUT_LIBRARIES}
)