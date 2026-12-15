# Algorithm Explanation

## Problem 1 – Circle Rasterization
1. Generate a 20 × 20 grid of evenly spaced gray points.
2. On left-button down, store the exact mouse coordinate as the circle center and clear the previous result.
3. While dragging, update the radius with `sqrt(dx*dx + dy*dy)` through a registered GLUT motion callback.
4. On release, divide the circumference into 72 angular sectors. In each sector, find the grid point with the smallest absolute radial error `abs(distance - radius)`.
5. Select the candidate only if its error is no greater than 0.78 times the smaller grid spacing.
6. Calculate inner and outer radii as the minimum and maximum center-to-selected-point distances. Draw the original circle thick blue and the bounds thin red.

## Problem 2 – Best-Fit Circle
For every selected point `(x,y)`, use `z=x*x+y*y` and fit `z + A*x + B*y + C = 0`. Accumulate the sums required for the 3 × 3 normal equations, solve the augmented matrix with Gaussian elimination and partial pivoting, then recover center `(-A/2,-B/2)` and radius `sqrt((A*A+B*B)/4-C)`. Singular systems and invalid radii are rejected.

## Coordinate system
The canvas framework exposes mouse and drawing coordinates with the origin at the upper-left. OpenGL drawing helpers convert Y to the lower-left OpenGL coordinate system. Grid locations and geometry remain in canvas coordinates throughout.
