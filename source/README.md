# InkLite

*A Lightweight SVG Vector Editor Built with Qt 6*

InkLite is a C++17, Qt-based SVG vector graphics editor focused on interactive drawing, precise geometry control, and custom SVG parsing and serialization. Instead of relying on Qt’s Graphics View or SVG scene abstractions, InkLite implements a fully custom canvas and rendering pipeline using `QPainter`.

The goal of the project is to provide a clean, responsive vector editor while keeping the internal architecture explicit, extensible, and easy to reason about.

---

# Prerequisites

Before building or running InkLite, ensure the following tools are installed:


### 1. C++17 Compatible Compiler

* **Windows**: MSVC (via Visual Studio 2022)
  [https://visualstudio.microsoft.com/](https://visualstudio.microsoft.com/)
* **macOS**: Apple Clang (via Xcode Command Line Tools)

  ```bash
  xcode-select --install
  ```
* **Linux**: GCC or Clang

  ```bash
  sudo apt install build-essential
  ```

### 2. Qt 6 (Widgets + SVG Modules)

Download Qt 6 from:
[https://www.qt.io/download](https://www.qt.io/download)

During installation, ensure:

* Qt 6.x is selected
* Qt Widgets module
* Qt SVG module
* CMake support

### 3. CMake (≥ 3.16)

Download from:
[https://cmake.org/download/](https://cmake.org/download/)

Verify installation:

```bash
cmake --version
```

---

# Build Instructions

```bash
mkdir build
cd build
cmake ..
cmake --build .
```
```bash
chmod +x run.sh
./run.sh
```


---

# Running the Application

## macOS / Linux

After building:

```bash
./vector_editor
```

On macOS (if built as an app bundle), it may also appear as:

```bash
open vector_editor.app
```

## Windows

After building:

```
build\Debug\vector_editor.exe
```

Or:

```
build\Release\vector_editor.exe
```

If Qt DLL errors appear, ensure your Qt kit matches your compiler and that Qt’s bin directory is in your PATH.

---

# Project Structure

```
source/
├── main.cpp
├── app/
│   ├── canvas.*              # Interactive drawing canvas
│   ├── main_window.*         # Menus, toolbars, UI logic
│   ├── resources.qrc         # Icons and SVG assets
├── model/
│   ├── graphic_object.*      # Base class for all drawable objects
│   ├── shape classes         # Circle, Rectangle, Line, Polygon, etc.
│   ├── property_dialog.*     # Editable object properties
├── parser/
│   ├── svg_parser.*          # Custom SVG reader
│   ├── svg_writer.*          # Custom SVG writer
```

---

# Drawing Workflow

InkLite follows a clear and consistent interaction model.

## 1. Select a Shape Tool

Choose a shape from the drawing toolbar:

* Circle
* Rectangle
* Line
* Hexagon
* Polygon
* Freehand
* Text

## 2. Click and Drag on the Canvas

* Press the mouse button to begin drawing.
* Drag to define size and geometry.
* A live preview is rendered continuously using `QPainter`.
* Release the mouse to commit the object.

For polygons:

* Each mouse click adds a vertex.
* Press **Enter** to close the polygon.
* Press **Esc** to cancel.

For freehand:

* Points are sampled approximately every 5 pixels while dragging.
* This produces smooth strokes without oversampling.

## 3. Selection and Editing

* Switch to the Select tool.
* Click an object to select it.
* A custom bounding box appears.
* Toolbar controls automatically sync with the object’s properties.

You can modify:

* Fill color
* Stroke color
* Stroke width

Changes apply immediately and are undoable.

---

# Cut, Copy, Paste and Erase

Editing operations are implemented at the object level:

* **Copy**: Creates a deep clone of the selected object.
* **Cut**: Removes the object and stores it temporarily.
* **Paste**: Inserts the cloned object at the mouse click location.
* **Eraser**: Deletes objects using precise geometry-based hit detection (`containsPoint()`).

All operations are tracked in the undo/redo system.

---

# Property Panel

When an object is selected, a movable non-modal property dialog appears.

It allows editing:

* Position (Top-left X, Y)
* Width and Height
* Shape-specific parameters (e.g., corner radius)
* Stroke color
* Fill color
* Stroke width
* Text attributes (for text objects)

Changes are applied live and recorded for undo/redo.

---

# Architecture

InkLite is built around a modular, extensible architecture separating rendering, data modeling, and user interaction.

## Architectural Layers

### Model

* Owns and manages vector objects.
* Defines `GraphicObject` base class.
* Shape subclasses implement geometry and serialization.
* Independent of UI and rendering details.

### View

* Custom `Canvas` widget.
* Implements painting via `QPainter`.
* Handles hit detection and visual feedback.
* No reliance on Qt Graphics View.

### Controller

* `MainWindow` coordinates tools and state.
* Manages tool selection and command execution.
* Connects UI actions to model updates.

## Key Components

* **Diagram**: Owns all graphic objects.
* **GraphicObject**: Abstract base for all shapes.
* **Shape subclasses**: Implement geometry + rendering logic.
* **Canvas**: Painting surface and interaction layer.
* **MainWindow**: UI orchestration.

Undo/redo is implemented via explicit action stacks storing:

* Action type (Add, Modify, Remove)
* Object state before change
* Object state after change

---

# SVG Import and Export

InkLite uses a custom stream-based SVG parser and writer.

## Supported Shapes

* `<circle>`
* `<rect>`
* `<line>`
* `<polygon>`
* `<polyline>` (for freehand)
* `<text>`

## Supported Attributes

* `stroke`
* `fill`
* `stroke-width`
* Position attributes (x, y, cx, cy, etc.)
* Width and height
* Basic text attributes

Default values are applied when attributes are missing.

Each shape implements a `toSVG()` method, ensuring deterministic, clean output.

---

# File Menu Commands

| Command | Description               |
| ------- | ------------------------- |
| New     | Clears the current canvas |
| Open    | Loads an SVG file         |
| Save    | Saves to the current file |
| Save As | Saves to a new file       |
| Close   | Exits the application     |

If unsaved changes exist, New, Open, and Close prompt the user to save.

---

# Future Enhancements

Planned and possible enhancements include:

* Zoom and pan support
* Grid snapping and alignment guides
* Layer management
* Multi-object selection and group transforms
* Bezier curves and advanced path editing
* Export to additional vector formats (PDF, EPS)
* Keyboard shortcut customization
* Plugin-based shape extensions

---

