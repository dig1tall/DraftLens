cmake_minimum_required(VERSION 3.16)

project(DraftLens
        VERSION 1.0.0
        DESCRIPTION "Raster graphics editor and real-time geometric shape detector"
        LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)


list(APPEND CMAKE_PREFIX_PATH "$ENV{QT6_DIR}")
if(DEFINED ENV{OPENCV_DIR} AND NOT DEFINED OpenCV_DIR)
        set(OpenCV_DIR "$ENV{OPENCV_DIR}")
endif()

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)

set(GUI_SOURCES
        src/gui/paint_canvas.cpp
        include/gui/paint_canvas.h
        src/gui/main_window.cpp
        include/gui/main_window.h
        src/gui/detection_panel.cpp
        include/gui/detection_panel.h
        src/gui/detector_config_dialog.cpp
        include/gui/detector_config_dialog.h
)

set(CORE_SOURCES
        src/core/i_shape_detector.cpp
        include/core/i_shape_detector.h
        src/core/geometry_shape_detector.cpp
        include/core/geometry_shape_detector.h
        src/core/detection_worker.cpp
        include/core/detection_worker.h
)

add_executable(DraftLens
        src/main.cpp
        ${GUI_SOURCES}
        ${CORE_SOURCES}
)


if(WIN32)
        set_target_properties(DraftLens PROPERTIES WIN32_EXECUTABLE TRUE)
endif()

target_include_directories(DraftLens
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
        ${OpenCV_INCLUDE_DIRS}
)

target_link_libraries(DraftLens
        PRIVATE
        Qt6::Widgets
        ${OpenCV_LIBS}
)

if(MSVC)
        target_compile_options(DraftLens PRIVATE /W4 /permissive-)
else()
        target_compile_options(DraftLens PRIVATE -Wall -Wextra -Wpedantic)
endif()

source_group("GUI" FILES ${GUI_SOURCES})
source_group("Core" FILES ${CORE_SOURCES})