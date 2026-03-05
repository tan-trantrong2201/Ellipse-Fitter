cmake_minimum_required(VERSION 3.16)
project(EllipseFitter LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_package(Qt5 COMPONENTS Widgets Concurrent REQUIRED)
find_package(OpenCV REQUIRED)
find_package(Eigen3 REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS} ${EIGEN3_INCLUDE_DIR})
add_executable(EllipseFitter
    src/main.cpp
    src/MainWindow.cpp src/MainWindow.h
    src/CameraWorker.cpp src/CameraWorker.h
    src/EllipseFitter.cpp src/EllipseFitter.h
    src/RansacEllipse.cpp src/RansacEllipse.h
    src/VisionUtils.cpp src/VisionUtils.h
    src/resources.qrc
)
target_link_libraries(EllipseFitter PRIVATE Qt5::Widgets Qt5::Concurrent ${OpenCV_LIBS})