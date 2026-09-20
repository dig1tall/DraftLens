cmake_minimum_required(VERSION 3.20)
project(ShapeEditor)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# Путь к Qt
list(APPEND CMAKE_PREFIX_PATH "D:/C++/library/Qt/6.11.2/mingw_64")

# Путь к OpenCV MSVC
set(OpenCV_DIR "D:/C++/library/opencv/build")

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(ShapeEditor main.cpp)

target_link_libraries(ShapeEditor PRIVATE Qt6::Widgets ${OpenCV_LIBS})