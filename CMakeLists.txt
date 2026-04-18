cmake_minimum_required(VERSION 3.20)
project(ObjectDetector)

find_package(OpenCV REQUIRED)

add_executable(
  run.out
  main.cpp
)

target_link_libraries( run.out PRIVATE ${OpenCV_LIBS})
