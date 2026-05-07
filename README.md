# FieldStrips

This project is a port of the original code for **Stripe Patterns on Surfaces**, originally authored by **Keenan Crane**.

## Original Research
The algorithms implemented in this codebase are based on the following research papers:

*   Knöppel, Crane, Pinkall, Schröder, ["Stripe Patterns on Surfaces"](http://brickisland.net/stripes/) (ACM Transactions on Graphics 2015)
*   Knöppel, Crane, Pinkall, Schröder, ["Globally Optimal Direction Fields"](http://brickisland.net/optfield/) (ACM Transactions on Graphics 2013)
*   Crane, Desbrun, and Schröder, ["Trivial Connections on Discrete Surfaces"](http://brickisland.net/sgp2010.pdf) (SGP 2010)

## Credits & Contributions
*   **Original Author & Researcher:** Keenan Crane (Carnegie Mellon University).
*   **Original Codebase:** The original implementation can be found at [Keenan Crane's website](http://geometry.cs.cmu.edu/software).
*   **Porting:** This repository serves as a port of the original code, specifically modernized and tested on **Mac-M1 (Apple Silicon)**. The porting process involved:
    *   Updating the codebase to **C++20** standards.
    *   Replacing the legacy Makefile with a modern, cross-platform **CMake** build system.
    *   Refactoring the project structure into modular **apps** and libraries.
    *   Adding **unit tests** to ensure algorithmic correctness during the porting process.
    *   **No credit is taken for the underlying research, mathematics, or original algorithmic implementation.**

## Overview
The basic function of this program is to compute a pattern of evenly-spaced stripes aligned with a given direction field. It implements variants of algorithms for generating smooth direction fields and curvature-aligned fields, as well as trivial connections for manual singularity placement.

## Building

### Dependencies
1.  **SuiteSparse:** For numerical linear algebra.
2.  **OpenGL / GLUT:** For visualization.
3.  **CMake:** (New) Added to handle cross-platform builds more effectively.

### Compilation
To build the project:
```bash
mkdir build
cd build
cmake ..
make
```

## Running
To run the application:
```bash
./stripe data/bunny.obj
```

## User Interface
*   **SPACE**: Compute a stripe pattern aligned with the globally smoothest direction field.
*   **c**: Compute a stripe pattern aligned with the minimum principal curvature direction.
*   **d**: Toggle display of input direction field.
*   **s**: Set draw mode to smooth shaded.
*   **f**: Set draw mode to wireframe.
*   **w**: Write mesh to `out.obj`; the stripe pattern is stored in the texture coordinates.
*   **1**: Compute just a 1D stripe pattern.
*   **2**: Compute two orthogonal coordinates to get a 2D parameterization (saved to disk).
*   **e**: Edit the input direction field.
*   *** **: Toggle singularities.
*   **- / +**: Decrease/Increase stripe frequency.
*   **( / )**: Rotate field left/right.
*   **TAB**: Animate rotating stripe pattern.
*   **r**: Reload the input mesh from disk.
*   **ESC**: Exit.

**Editing Mode:**
In edit mode (`e`), **ALT-CLICK** on a pair of triangles to adjust singularities:
*   Clicking on nonsingular triangles creates an equal and opposite pair.
*   Clicking on an equal and opposite pair removes both.
*   Clicking on a singularity and a nonsingular triangle moves the singularity.
