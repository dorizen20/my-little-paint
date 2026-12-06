cmake_minimum_required(VERSION 3.16)
project(PaintPlus VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

add_executable(MyPaint
  src/main.cpp
  src/view/MainWindow.cpp
  src/view/Canvas.cpp 
  src/model/Document.cpp
  src/tools/EraserTool.cpp
  src/tools/BrushTool.cpp
)

target_link_libraries(MyPaint PRIVATE Qt6::Widgets)
