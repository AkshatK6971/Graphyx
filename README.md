# Graphyx - Micro Vector Editor

**Graphyx** is a lightweight, professional-grade **Qt-based vector graphics editor** focused on interactive drawing, precise geometry control, and custom SVG parsing and serialization built with **modern C++ practices**, **clean architecture**, and **extensible design patterns**.

**Perfect for:** quick vector designs, SVG editing, prototyping graphics-heavy applications, and learning **Qt + design patterns in C++**.

---

## Features

### Core Drawing Tools

- **Lines** – draw straight line segments
- **Rectangles** – axis-aligned or rotated rectangles
- **Circles** – perfect circles and ellipses
- **Polygons** – multi-point custom shapes
- **Freehand** – draw organic curves
- **Text** – add and format text objects

While dragging the mouse, geometric shapes such as circles, rectangles, lines and polygons are continuously updated and previewed in **real time**.

### Selection and Editing

Object selection is **geometry-driven**. Each shape implements **geometry-aware hit detection**, enabling precise selection beyond simple bounding-box checks.

When an object is selected:

- A **custom bounding box** is drawn
- The object becomes **editable**
- The **Property Panel** shows various editable properties of the shape

### Property Panel

When an object is selected, the Property Panel shows:

- **Position** *(X, Y coordinates)*
- **Dimensions** *(Width, Height)*
- **Fill & Stroke Colors**
- **Stroke Width**
- **Rotation** *(if applicable)*
- **Font Properties** *(for text objects)*

All edits are recorded for **undo/redo**.

### Styling Controls

Stroke color, fill color, and stroke width can be changed at any time.
When an object is selected, toolbar controls automatically sync to reflect that object’s current properties, making **post-edit styling intuitive and consistent**.

### Editing Operations

Copy, cut, paste, erase, undo and redo operations are implemented **explicitly at the object level**.

- **Copy** creates a **deep clone** of the selected object
- **Cut** removes the object and stores it temporarily
- **Paste** places the object at the mouse click location
- **Eraser** deletes objects by **geometry hit-testing**

All operations are **undoable**.

Undo and redo are implemented using **explicit action stacks** built around **reversible command callbacks** rather than full state snapshotting.

Each user operation is represented as an **action entry** containing executable logic for both forward and reverse transitions:

- **Execute function** — applies the operation (e.g., add, modify, delete)
- **Undo function** — reverses the operation by restoring the prior state
- **Action metadata** — identifies the operation type and affected objects

Instead of storing complete object snapshots, the system records the **minimal functional transformations** required to move between states. During undo/redo traversal, these stored functions are invoked in reverse or forward order respectively.

This approach provides:

- **Memory efficiency** — avoids duplicating full object states
- **Deterministic reversibility** through paired action callbacks
- **Scalable history management** for large diagrams
- **Fine-grained control** over complex edits and property changes

By modeling edits as **reversible operations**, the editor maintains a predictable and extensible history system while keeping runtime and storage overhead low.

### SVG Support

- **Custom stream-based SVG parser and serializer**
- Reads **standard SVG files** with geometry preservation
- Exports to **valid SVG 1.1 / 2.0 compliant documents**
- **Unsaved changes prompts** integrated into **New, Open, and Close workflows**
- Supports common shape elements:
  - `<line>`
  - `<rect>`
  - `<circle>`
  - `<polygon>`
  - `<path>`
  - `<text>`

---

## Architecture

The editor is built around a **modular, extensible architecture** that separates rendering, data modeling, and user interaction.

At its core is a **custom canvas and rendering pipeline** implemented using `QPainter`, avoiding Qt’s Graphics View framework.
This provides **full control** over drawing, hit detection, and object lifecycle management while keeping the system **lightweight and predictable**.

The application follows a structured separation of responsibilities:

### Architectural Layers

| Layer          | Responsibility                                              |
| -------------- | ----------------------------------------------------------- |
| **Model**      | Data structures representing vector objects and diagrams    |
| **View**       | Custom canvas responsible for rendering and visual feedback |
| **Controller** | UI orchestration, tool handling, and command execution      |

### Key Components

- `Diagram` → Owns and manages all graphic objects
- `GraphicObject` → Abstract base for all shapes
- Shape subclasses → Geometry + rendering logic
- `Canvas` → Interaction + painting surface
- `MainWindow` → Tool/state coordination

This separation ensures:

- **Maintainability**
- **Testability**
- **Feature extensibility** *(new tools/shapes)*

---

## **Technology Stack**

- **Language:** C++17
- **Framework:** Qt 6 Widgets
- **Build System:** CMake **3.16+**

---

## **Project Structure**

```zsh
src/
├── main.cpp                             # Application entry point
│
├── commands/                            # Undo/redo command implementations
│   ├── Command.hpp                      # Abstract command interface
│   ├── AddObjectCommand.{hpp,cpp}       # Add object to diagram
│   ├── DeleteObjectCommand.{hpp,cpp}    # Remove object from diagram
│   ├── PropertyChangeCommand.{hpp,cpp}  # Modify object properties
│   └── UndoRedoStack.{hpp,cpp}          # Manages command history
│
├── gui/                                 # GUI components
│   ├── MainWindow.{hpp,cpp}             # Main application window
│   ├── Canvas.{hpp,cpp}                 # Drawing canvas & interaction
│   ├── PropertyPanel.{hpp,cpp}          # Property editor dock widget
│ 
├── images/                              # UI assets & icons
│
├── models/                              # Vector graphic objects
│   ├── GraphicObject.{hpp,cpp}          # Base class for all shapes
│   ├── Diagram.{hpp,cpp}                # Container for graphic objects
│   ├── Line.{hpp,cpp}                   # Line segment
│   ├── Rectangle.{hpp,cpp}              # Rectangle shape
│   ├── Circle.{hpp,cpp}                 # Circle/ellipse shape
│   ├── Polygon.{hpp,cpp}                # Multi-point polygon
│   ├── FreeHand.{hpp,cpp}               # Freehand drawn path
│   └── Text.{hpp,cpp}                   # Text object
│
└── parser/                              # SVG I/O
    ├── SvgParser.{hpp,cpp}              # Parse SVG files to diagram
    └── SvgWriter.{hpp,cpp}              # Export diagram to SVG
```

---

## Getting Started

### Prerequisites

- **Qt 6.x (Widgets module)** – <https://www.qt.io/download>
- **CMake ≥ 3.16** – <https://cmake.org/download/>
- **C++17 Compiler**

  - GCC **8+**
  - Clang **7+**
  - MSVC **2017+**

---

### Build Instructions

#### Windows (MSVC)

```zsh
mkdir build
cd build
cmake .. -G "Visual Studio 17 2022"
cmake --build . --config Release
```

#### macOS (Clang)

```zsh
mkdir build
cd build
cmake ..
cmake --build . --config Release
```

#### Linux (GCC)

```zsh
mkdir build
cd build
cmake ..
cmake --build . -j$(nproc)
```

---

### Running the Application

```zsh
# Windows
build/Release/MicroVectorEditor.exe

# macOS / Linux
./build/MicroVectorEditor
```

---

## User Guide

### Keyboard Shortcuts (Windows)

| **Action**   | **Shortcut**   |
| ------------ | -------------- |
| New Document | `Ctrl+N`       |
| Open File    | `Ctrl+O`       |
| Save File    | `Ctrl+S`       |
| Save File As | `Ctrl+Shift+S` |
| Cut          | `Ctrl+X`       |
| Copy         | `Ctrl+C`       |
| Paste        | `Ctrl+V`       |
| Undo         | `Ctrl+Z`       |
| Redo         | `Ctrl+Y`       |
| Delete       | `Delete`       |
| Quit         | `Ctrl+F4`      |

---

### Drawing Workflow

- **Select a Tool** – Choose from the toolbar or menu
- **Draw on Canvas** – Click and drag to create shapes
- **Edit Properties** – Use the **Property Panel** to adjust colors, dimensions, etc.
- **Organize** – Use cut/copy/paste to duplicate and arrange objects
- **Export** – Save your work as **SVG**

---

## Future Enhancements

- **Zoom & Pan** – navigate large canvases
- **Grid Snapping** – precise alignment
- **Grouping & Layers** – organize complex drawings
- **Gradients & Patterns** – advanced styling
- **Multi-Format Export** – PNG, PDF, WebP
- **Transform Tools** – rotation, skew, scale
- **Plugin Architecture** – extensible custom tools
- **Dark Mode** – improved UI aesthetics
- **Keyboard Shortcuts Editor** – customizable bindings
