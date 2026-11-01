cmake_minimum_required(VERSION 3.16)
project(DraftLens CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Указываем путь к установленной версии Qt6 (Замени путь на свой!)
set(CMAKE_PREFIX_PATH "D:/C++/library/Qt/6.11.2/msvc2022_64") # или msvc2019_64
set(OpenCV_DIR "D:/C++/library/opencv/build")

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(OpenCV REQUIRED)

include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(DraftLens
        src/main.cpp
        # GUI модули
        src/gui/paint_canvas.cpp
        include/gui/paint_canvas.h
        src/gui/main_window.cpp
        include/gui/main_window.h
        src/gui/detection_panel.cpp
        include/gui/detection_panel.h
        src/gui/detector_config_dialog.cpp
        include/gui/detector_config_dialog.h
        # Core модули (ядро детекции и воркер)
        src/core/i_shape_detector.cpp
        include/core/i_shape_detector.h
        src/core/geometry_shape_detector.cpp
        include/core/geometry_shape_detector.h
        src/core/detection_worker.cpp
        include/core/detection_worker.h
)

target_link_libraries(DraftLens
        PRIVATE
            Qt6::Widgets
            ${OpenCV_LIBS}
        )