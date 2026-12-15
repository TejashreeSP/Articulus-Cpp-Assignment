# Articulus – C++ Circle Algorithms Assignment

Candidate: Tejashree S.P.

This project extends the supplied Visual Studio / OpenGL / GLUT starter code and implements both mandatory assignment problems. The two tasks are available as modes in one executable.

## Contents
- `Assignment/Assignment.sln` – Visual Studio solution.
- `Assignment/Assignment/Assignment.vcxproj` – Win32 Visual C++ project (original VS2013 toolset).
- `Canvas.h/.cpp` – supplied canvas framework, extended with mouse-motion forwarding.
- `MyCanvas.h/.cpp` – grid model, interaction, rendering and circle algorithms.
- `glut.h`, `glut32.lib`, `glut32.dll` – dependencies supplied in the starter archive.

## Requirements and build
- Windows with Visual Studio C++ desktop development tools.
- The project is configured for the original Visual Studio 2013 (`v120`) Win32 toolset. If using a newer Visual Studio, retarget the project to an installed toolset.
- Build the `Assignment` solution using **Win32** and Debug or Release.
- Run the resulting executable from Visual Studio. Keep the supplied `glut32.dll` beside the executable (typically the project output folder) or on the Windows DLL search path.
- The starter includes a Win32 GLUT import library. Do not switch to x64 unless matching x64 GLUT binaries are supplied.

## Controls
### Problem 1 – Circle Rasterization
- Starts in this mode.
- Hold the left mouse button, drag to set the circle radius, then release.
- The exact mouse-down location is the center. Selected grid points are blue, the original circle is thick blue, and the inner/outer bounds are thin red.
- Start another drag to clear the previous result.

### Problem 2 – Best-Fit Circle
- Press `2` to enter this mode.
- Click a grid point to select it (blue); click it again to deselect it.
- Press `G` to calculate the algebraic least-squares circle.
- Press `C` to clear all points and the fitted circle.
- Press `1` to return to Problem 1.

### General
- `Esc` exits the application.

## Algorithms
### Shared 20 × 20 grid
The canvas creates 400 evenly spaced points, initially gray. Grid coordinates use the canvas' top-left origin. A click is accepted only when it is sufficiently close to a grid point.

### Problem 1 – Circle rasterization
The circle center is captured from mouse-down and the radius is updated during GLUT mouse-motion events using Euclidean distance. On release, each grid point is assigned to one of 72 angular sectors. The nearest grid point to the ideal circumference in each sector is selected when its radial error is within 0.78 grid spacings. The inner and outer radii are the minimum and maximum distances from the original center among selected points. If no point passes the tolerance, the original circle remains visible and the status line explains the result.

### Problem 2 – Best-fit circle
For selected points, the program fits `x² + y² + A*x + B*y + C = 0` by forming the 3 × 3 least-squares normal equations. It solves the system using Gaussian elimination with partial pivoting, then computes center `(-A/2, -B/2)` and radius `sqrt((A²+B²)/4 - C)`. Singular, collinear/unstable, non-real and non-finite results are rejected.

## Design notes and limitations
- Geometry calculations are separated from the OpenGL drawing helpers, while the small assignment remains easy to navigate in the supplied `MyCanvas` class.
- No third-party libraries were added.
- The least-squares circle fit is an algebraic fit; it minimizes algebraic residuals rather than exact geometric distances.
- Rasterization uses a documented sector-and-tolerance strategy because the assignment does not prescribe a unique rasterization tolerance. Very small circles may not intersect enough grid points to produce highlighted points.
- The project targets the supplied Win32 GLUT dependency and the legacy Visual Studio project format.

## Testing status
The source and project files have been prepared against the assignment requirements. This environment cannot launch the Windows GLUT GUI, so a successful Windows build and interactive runtime test must be confirmed in Visual Studio on the target machine. See `Documentation/Testing_Report.md` for the verification checklist.
