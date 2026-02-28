cmake_minimum_required(VERSION 3.16)
project(COL290_1)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets Svg)

set(SOURCES
    source/main.cpp

    source/app/main_window.cpp
    source/app/main_window_help.cpp
    source/app/main_window_tool1.cpp
    source/app/main_window_tool2.cpp
    source/app/main_window_file.cpp
    source/app/main_window_shape.cpp
    source/app/main_window_file_func.cpp
    source/app/canvas.cpp
    source/app/canvas_mouse.cpp
    source/app/canvas_mousepress.cpp
    source/app/canvas_getter.cpp
    source/app/canvas_paint.cpp
    source/app/canvas_setter.cpp
    source/app/canvas_ur.cpp
    source/app/resources.qrc

    source/model/graphic_object.cpp
    source/model/circle.cpp
    source/model/circle_sg.cpp
    source/model/rectangle.cpp
    source/model/rectangle_2.cpp
    source/model/line.cpp
    source/model/line_2.cpp
    source/model/text.cpp
    source/model/text_2.cpp
    source/model/diagram.cpp
    source/model/hexagon.cpp
    source/model/hexagon_2.cpp
    source/model/polyline.cpp
    source/model/polyline_2.cpp
    source/model/polygon.cpp
    source/model/property_dialog.cpp

    source/parser/svg_parser.cpp
    source/parser/parser_shape.cpp
    source/parser/parser_text.cpp
    source/parser/parser_polyline.cpp
    source/parser/svg_writer.cpp
)

add_executable(vector_editor ${SOURCES})

target_include_directories(vector_editor PRIVATE source)
target_link_libraries(vector_editor
    Qt6::Widgets
    Qt6::Svg
)

