<h1 align="center">DraftLens</h1>

<p align="center">
  A raster graphics editor that recognizes the shapes you draw — live, in background threads.<br>
  Built with C++17, Qt 6 and OpenCV.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=c%2B%2B&logoColor=white" alt="C++17">
  <img src="https://img.shields.io/badge/Qt-6-41CD52?logo=qt&logoColor=white" alt="Qt 6">
  <img src="https://img.shields.io/badge/OpenCV-4-5C3EE8?logo=opencv&logoColor=white" alt="OpenCV 4">
  <img src="https://img.shields.io/badge/CMake-064F8C?logo=cmake&logoColor=white" alt="CMake">
  <img src="https://img.shields.io/badge/platform-Windows-0078D6?logo=windows&logoColor=white" alt="Windows">
</p>

<p align="center"><img src="docs/images/demo.gif" alt="DraftLens demo" width="800"></p>

## About

DraftLens combines a familiar drawing editor with a computer-vision module. You sketch on the canvas, and detectors running in separate threads continuously analyze the image and list every geometric shape they find — without blocking the UI.

The detector module is built around a common interface, so new recognition algorithms can be plugged in without reworking the rest of the application.

Developed as a course project at BSUIR (Minsk), 2026.

## Features

**Drawing editor**
- Pen, eraser, flood fill and eyedropper tools; brush width 1–50 px; color palette and full color dialog
- Unlimited undo / redo (snapshot-based), clear canvas, canvas resize (extends with white space or crops)
- Open and save PNG, JPG/JPEG and BMP; unsaved-changes prompt (Save / Discard / Cancel)
- Status bar with live cursor coordinates and canvas size; keyboard shortcuts

**Shape recognition**
- Recognizes triangles, quadrilaterals (squares, rectangles), polygons, ellipses and circles
- Runs automatically after every canvas change: stroke, fill, undo/redo, file open
- Collapsible detector panel: add or delete detectors at runtime, results shown as an expandable tree
- Each detector lives in its own `QThread`; threads are stopped cleanly when a detector is removed or the app is closed
- Works as a plain editor when no detector is active — no background load

<p align="center"><img src="docs/images/main-window.png" alt="DraftLens main window" width="900"></p>

## How recognition works

`GeometryShapeDetector` runs a three-stage pipeline:

1. **Preprocessing** — convert to grayscale and smooth with a Gaussian filter.
2. **Processing** — edge detection (Canny followed by dilation, or threshold binarization), contour search (external contours only, `RETR_EXTERNAL`) and polygonal approximation of each contour.
3. **Decision making** — reject degenerate contours, classify the rest and build the list of `DetectedObject` (class name, key points, bounding box).

To avoid false positives on stray lines, open strokes and noise, contours must pass three geometric filters:

| Filter | What it rejects |
| :--- | :--- |
| Minimum contour area | dots, artifacts, tiny noisy strokes |
| Compactness (`area / perimeter²`) | open strokes and long, thin lines |
| Bounding-box fill ratio | diagonal segments and elongated non-compact contours |

## Architecture

```mermaid
flowchart LR
    A["PaintCanvas<br/>canvas changed"] -->|detectionRequested| B["MainWindow::runDetection<br/>QImage → cv::Mat (BGR)"]
    B -->|"queued call, one per detector"| C["DetectionWorker<br/>own QThread"]
    C --> D["IShapeDetector::engine()<br/>preprocess → process → decide"]
    D -->|DetectFinish| E["DetectionPanel<br/>Found objects tree"]
```

| Module | Classes | Responsibility |
| :--- | :--- | :--- |
| **GUI** | `MainWindow`, `PaintCanvas`, `DetectionPanel`, `DetectorConfigDialog` | Window, menus and toolbar; canvas, tools and history; detector panel and results tree |
| **Core** | `IShapeDetector`, `GeometryShapeDetector`, `DetectionWorker` | Detector interface, geometric shape detector, background execution of detectors |

Design decisions:

- **Template Method** — `IShapeDetector::engine()` fixes the preprocess → process → classify sequence; concrete detectors implement the stages.
- **One worker thread per detector** — `DetectionWorker` is moved to its own `QThread`; work is queued with `Qt::QueuedConnection`, and results return to the GUI thread the same way, so the interface never freezes.
- **Per-detector result storage** — `DetectionPanel` keeps results by detector name, so several detectors work independently.
- **Signals and slots** connect the GUI and core modules; global parameters live in `config.h`; the code is documented in Doxygen style.

<details>
<summary>Project structure</summary>

```text
DraftLens/
├── assets/
│   ├── Triangle.jpg
│   ├── Quadrilaterals.jpg
│   └── OtherShapes.jpg
├── include/
│   ├── core/    # i_shape_detector.h, geometry_shape_detector.h, detection_worker.h
│   ├── gui/     # main_window.h, paint_canvas.h, detection_panel.h, detector_config_dialog.h
│   └── config.h # global parameters (canvas size, CV constants)
├── src/
│   ├── core/    # implementations of the detection module
│   ├── gui/     # implementations of the GUI module
│   └── main.cpp
├── CMakeLists.txt
├── Doxyfile
├── LICENSE
└── .gitignore
```

</details>

## Getting Started

### Download

Windows 10 / 11 (x64). No installer needed: unzip and run `DraftLens.exe`.

➡️ **[Download the latest release](https://github.com/dig1tall/DraftLens/releases/latest)** — the archive includes the executable, Qt 6 and OpenCV runtime libraries, and sample test images in `assets/`. 
- If the app reports a missing DLL, install the Microsoft Visual C++ Redistributable (x64).

### Build from source

**Requirements:** a C++17 compiler (developed with MSVC 2022), CMake 3.20+, Ninja (recommended), Qt 6 (desktop kit, e.g. `msvc2022_64`), OpenCV with `OpenCVConfig.cmake`. Qt and OpenCV are not part of the repository; `CMakeLists.txt` contains no machine-specific paths.

```bash
git clone https://github.com/dig1tall/DraftLens.git
cd DraftLens

cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="C:/Qt/6.x.x/msvc2022_64" -DOpenCV_DIR="C:/opencv/build/x64/vc16/lib"
cmake --build build
```

Then make the runtime libraries available next to `DraftLens.exe`: deploy Qt with `windeployqt` and copy the OpenCV DLL (`opencv_world*.dll`).

<details>
<summary>Using CMake presets (CLion / VS Code)</summary>

Create `CMakeUserPresets.json` in the project root (it is listed in `.gitignore`) and adjust the paths to your Qt 6 and OpenCV installations:

```json
{
  "version": 4,
  "cmakeMinimumRequired": { "major": 3, "minor": 20, "patch": 0 },
  "configurePresets": [
    {
      "name": "debug",
      "displayName": "Debug",
      "generator": "Ninja",
      "binaryDir": "${sourceDir}/cmake-build-debug",
      "cacheVariables": {
        "CMAKE_BUILD_TYPE": "Debug",
        "CMAKE_PREFIX_PATH": "C:/Qt/6.x.x/msvc2022_64",
        "OpenCV_DIR": "C:/opencv/build/x64/vc16/lib"
      }
    },
    {
      "name": "release",
      "displayName": "Release",
      "generator": "Ninja",
      "binaryDir": "${sourceDir}/cmake-build-release",
      "cacheVariables": {
        "CMAKE_BUILD_TYPE": "Release",
        "CMAKE_PREFIX_PATH": "C:/Qt/6.x.x/msvc2022_64",
        "OpenCV_DIR": "C:/opencv/build/x64/vc16/lib"
      }
    }
  ],
  "buildPresets": [
    { "name": "debug", "configurePreset": "debug" },
    { "name": "release", "configurePreset": "release" }
  ]
}
```

Then:

```bash
cmake --preset release
cmake --build --preset release
```

</details>

## Usage

1. Launch `DraftLens.exe` — an empty white canvas opens.
2. In the detector panel on the right click **+ Add detector** and confirm **Geometry Detector**.
3. Draw a closed shape — it appears in **Found objects** within a moment.
4. To remove a detector, select it in **Active detectors** and choose **Delete detector**.

For best results draw closed shapes of reasonable size; very small strokes and open lines are filtered out on purpose.

| Shortcut | Action |
| :--- | :--- |
| `Ctrl+N` | New image |
| `Ctrl+O` | Open file |
| `Ctrl+S` / `Ctrl+Shift+S` | Save / Save as |
| `Ctrl+Z` / `Ctrl+Y` | Undo / Redo |

Canvas size is changed via **Image → Canvas Resize**.

## Testing

The application was verified with 28 manual test cases covering all 14 functional requirements (drawing tools, history, file I/O, canvas resize, detector lifecycle, recognition quality). Eight initial failures were fixed and re-tested. The most notable ones:

| Problem | Fix |
| :--- | :--- |
| False detections on single lines, open strokes and noise | Three-stage geometric contour filter (area, compactness, bounding-box fill) |
| With several detectors, only the last result was shown | Results stored separately per detector |
| A newly added detector stayed idle until the next stroke | Detection is requested right after the detector starts |
| A single click with the pen left no mark | A dot is drawn when the start and end points coincide |

## Limitations and Roadmap

Known limitations of the current version:

- Only external contours are analyzed, so shapes nested inside other shapes are not recognized.
- Detector hyperparameters are fixed and cannot be changed from the UI.
- Selecting a result does not highlight the shape on the canvas yet; the result list cannot be filtered or sorted.

Planned:

- [ ] Neural-network detectors for more robust classification of hand-drawn and complex shapes
- [ ] Configurable detector parameters
- [ ] Highlight the selected shape on the canvas; filtering and sorting of results
- [ ] More editor features: zoom, selection and move, geometric primitives, grid and guides, transparent PNG export
- [ ] Split `MainWindow` into smaller modules

## License

See the [LICENSE](LICENSE) file.

---

Author: [@dig1tall](https://github.com/dig1tall)
