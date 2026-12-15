# Testing Report

The following tests are the required manual verification plan. The supplied environment does not provide Windows/GLUT GUI execution, so results are intentionally marked **Not run** rather than claiming unverified passes.

| Test | Expected result | Actual result | Status |
|---|---|---|---|
| Application startup | 20 × 20 gray grid appears | Not run – verify on Windows | Not run |
| Problem 1 mouse drag | Preview circle follows pointer | Not run – verify on Windows | Not run |
| Problem 1 release | Blue raster points and blue/red circles appear | Not run – verify on Windows | Not run |
| New circle | Previous raster result is cleared | Not run – verify on Windows | Not run |
| Problem 2 point selection | Click toggles gray/blue | Not run – verify on Windows | Not run |
| Problem 2 G key | Valid selected points produce a fitted circle | Not run – verify on Windows | Not run |
| Problem 2 C key | Grid and fit are cleared | Not run – verify on Windows | Not run |
| Insufficient points | Status message; no crash | Not run – verify on Windows | Not run |
| Collinear/unstable points | Fit rejected safely | Not run – verify on Windows | Not run |
| Esc key | Application exits | Not run – verify on Windows | Not run |

## Windows verification steps
1. Open `Assignment/Assignment.sln` in Visual Studio.
2. Select Win32 and build Debug.
3. Ensure `glut32.dll` is available beside the executable.
4. Run and complete every row above; update Actual result and Status with observed results.
