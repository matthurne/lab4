# Lab 4 — rotating 3D scene

A small OpenGL scene viewer: it loads a polygon scene from XML (textured house, plain cube) and spins it around an arbitrary axis.

**Live demo (any desktop or phone browser):** https://matthurne.github.io/lab4/ — drag to orbit, tap or press Space to pause/resume.

![image](https://github.com/matthurne/lab4/assets/677354/a7531268-e0fc-4a48-8c14-d47fdc68a0f8)

# History
This program originated as a lab assignment for Dr. Gene Chase's Fall 2005 CSC 487 course at Messiah College. It was originally written for Windows (SDL 1.2, fixed-function OpenGL, libxml++/GTKmm) and has since been modernized:

* SDL2 with an explicit OpenGL context (the old code relied on SDL 1.2 doing that implicitly)
* the fixed-function pipeline (`glBegin`, `glFrustum`, GLU, `glLight`…) replaced by a small shader renderer that targets OpenGL 3.3 core, OpenGL ES 3.0 and WebGL2
* libxml++/glibmm/sigc++ replaced by [pugixml](https://pugixml.org/), fetched automatically by CMake
* CMake build for desktop and for the browser (WebAssembly via Emscripten)
* GitHub Pages deployment of the web build

# Controls
| Action | Desktop | Touch |
|---|---|---|
| Orbit the camera | drag with the mouse | drag |
| Pause / resume rotation | click, or Space | tap |
| Quit | Esc | — |

# Building

## Desktop (macOS, Linux)
Requires CMake, a C++11 compiler, `pkg-config`, SDL2 and SDL2_image (e.g. `brew install cmake sdl2 sdl2_image`, or `apt install cmake libsdl2-dev libsdl2-image-dev`).

```
cmake -S . -B build
cmake --build build
cd bin
./lab4 scenes/house.xml
```

The executable is written to `bin/` and must be run from there, because the scene files refer to textures as `images/...`. Windows is not wired up: `src/GLHeaders.h` would need an OpenGL loader (such as glad).

Add `--screenshot out.bmp` after the scene file to render a few frames, save a BMP and exit (handy for testing without a display).

## Browser (WebAssembly)
Requires the [Emscripten SDK](https://emscripten.org/docs/getting_started/downloads.html).

```
emcmake cmake -S . -B build-web
cmake --build build-web
cd build-web/web && python3 -m http.server
```

Then open http://localhost:8000/. The page must be served over HTTP (it won't work from `file://`). Use `?scene=simple` for the cube.

## GitHub Pages
`.github/workflows/pages.yml` builds the web version and publishes it on every push to `main`. One-time setup: in the repository's **Settings → Pages**, set **Source** to **GitHub Actions**.

# Scenes
Scene files live in `bin/scenes/` (`house.xml`, `simple.xml`); textures in `bin/images/` (CC0, see `bin/images/CREDITS.md`). A scene is a list of `<polygon>` elements, each with vertices (position and texture coordinates), a normal, and per-side (`front`/`back`) colors and optional textures.

# Parameters
The rotation axis, starting angle and camera used to be typed in at a prompt when the program started:

```
Enter scene rotation vector (x1 y1 z1):  55 55 -92.5
Enter scene rotation vector (x2 y2 z2):  56 56.5 -92.5
Enter scene rotation angle (in degrees): 15
Enter camera’s initial position (x y z): 55 55 300
Enter camera’s initial look-at point (x y z): 55 55 -92.5
Enter camera’s initial up vector (x y z): 0 1 0
```

Those example values are now built into `src/main.cc` (a phone has no standard input). The files in `bin/parameters/` hold other sample values from the original prompt-driven version; they are no longer read.

# License
[MIT](LICENSE) © 2005-2026 Matthew R. Hurne. The build downloads [pugixml](https://pugixml.org/) (MIT) and links against SDL2 and SDL2_image (zlib), each under its own license. The textures are CC0 from [ambientCG](https://ambientcg.com).
