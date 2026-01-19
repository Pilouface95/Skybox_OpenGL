cmake_minimum_required(VERSION 3.27)
project(fisheye2epr)

set(CMAKE_CXX_STANDARD 17)

#OpenCV
find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})



add_executable(fisheye2epr main.cpp main1.cpp)
target_link_libraries(fisheye2epr ${OpenCV_LIBS})