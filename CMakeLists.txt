cmake_minimum_required(VERSION 3.16)

project(MicroVectorEditor LANGUAGES CXX)

# ---- C++ ----
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ---- Qt automation ----
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# ---- Qt ----
find_package(Qt6 REQUIRED COMPONENTS Widgets)

# ---- Executable ----
add_executable(MicroVectorEditor)

# ---- Sources ----
target_sources(MicroVectorEditor PRIVATE
    src/main.cpp

    # GUI
    src/gui/MainWindow.cpp
    src/gui/MainWindow.hpp
    src/gui/Canvas.cpp
    src/gui/Canvas.hpp
    src/gui/PropertyPanel.cpp
    src/gui/PropertyPanel.hpp

    # Models
    src/models/Diagram.cpp
    src/models/GraphicObject.cpp
    src/models/Circle.cpp
    src/models/Rectangle.cpp
    src/models/Line.cpp
    src/models/Polygon.cpp
    src/models/Text.cpp
    src/models/FreeHand.cpp

    src/models/Diagram.hpp
    src/models/GraphicObject.hpp
    src/models/Circle.hpp
    src/models/Rectangle.hpp
    src/models/Line.hpp
    src/models/Polygon.hpp
    src/models/Text.hpp
    src/models/FreeHand.hpp

    # SVG
    src/parser/SvgParser.cpp
    src/parser/SvgParser.hpp
    src/parser/SvgWriter.cpp
    src/parser/SvgWriter.hpp

    # Commands
    src/commands/Command.hpp
    src/commands/AddObjectCommand.cpp
    src/commands/AddObjectCommand.hpp
    src/commands/DeleteObjectCommand.cpp
    src/commands/DeleteObjectCommand.hpp
    src/commands/PropertyChangeCommand.cpp
    src/commands/PropertyChangeCommand.hpp
    src/commands/UndoRedoStack.cpp
    src/commands/UndoRedoStack.hpp

    # Icons
    src/resources.qrc
)

# ---- Include dirs ----
target_include_directories(MicroVectorEditor PRIVATE src)

# ---- Link ----
target_link_libraries(MicroVectorEditor PRIVATE Qt6::Widgets)
