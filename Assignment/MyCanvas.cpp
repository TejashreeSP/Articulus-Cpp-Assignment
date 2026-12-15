#include "MyCanvas.h"
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <sstream>
#include <limits>

namespace
{
    const int GRID_ROWS = 20;
    const int GRID_COLUMNS = 20;
    const int CIRCLE_SEGMENTS = 72;
    const GLfloat GRID_MARGIN = 30.0f;
    const GLfloat PI_VALUE = 3.14159265358979323846f;

    bool solveThreeByThree(double matrix[3][4], double result[3])
    {
        // Gaussian elimination with partial pivoting.
        for (int column = 0; column < 3; ++column) {
            int pivot = column;
            for (int row = column + 1; row < 3; ++row) {
                if (std::fabs(matrix[row][column]) > std::fabs(matrix[pivot][column]))
                    pivot = row;
            }
            if (std::fabs(matrix[pivot][column]) < 1.0e-10)
                return false;
            if (pivot != column) {
                for (int j = column; j < 4; ++j) {
                    const double temp = matrix[column][j];
                    matrix[column][j] = matrix[pivot][j];
                    matrix[pivot][j] = temp;
                }
            }
            const double divisor = matrix[column][column];
            for (int j = column; j < 4; ++j)
                matrix[column][j] /= divisor;
            for (int row = 0; row < 3; ++row) {
                if (row == column) continue;
                const double factor = matrix[row][column];
                for (int j = column; j < 4; ++j)
                    matrix[row][j] -= factor * matrix[column][j];
            }
        }
        for (int i = 0; i < 3; ++i) result[i] = matrix[i][3];
        return true;
    }
}

MyCanvas::MyCanvas()
    : _mode(RasterizationMode), _spacingX(0), _spacingY(0),
      _dragging(false), _hasRasterizedCircle(false),
      _circleCenterX(0), _circleCenterY(0), _circleRadius(0),
      _innerRadius(0), _outerRadius(0), _hasBestFit(false),
      _fitCenterX(0), _fitCenterY(0), _fitRadius(0),
      _status("Drag with the left mouse button to draw a circle.")
{
}

MyCanvas::~MyCanvas() {}

void MyCanvas::rebuildGrid()
{
    _grid.clear();
    if (_width <= 2 * GRID_MARGIN || _height <= 2 * GRID_MARGIN) return;
    _spacingX = (static_cast<GLfloat>(_width) - 2.0f * GRID_MARGIN) / (GRID_COLUMNS - 1);
    _spacingY = (static_cast<GLfloat>(_height) - 2.0f * GRID_MARGIN) / (GRID_ROWS - 1);
    for (int row = 0; row < GRID_ROWS; ++row) {
        for (int column = 0; column < GRID_COLUMNS; ++column) {
            GridPoint point;
            point.x = GRID_MARGIN + column * _spacingX;
            point.y = GRID_MARGIN + row * _spacingY;
            point.selected = false;
            _grid.push_back(point);
        }
    }
}

void MyCanvas::resetGrid()
{
    for (size_t i = 0; i < _grid.size(); ++i) _grid[i].selected = false;
    _hasBestFit = false;
}

void MyCanvas::resetRasterization()
{
    for (size_t i = 0; i < _grid.size(); ++i) _grid[i].selected = false;
    _hasRasterizedCircle = false;
    _circleRadius = _innerRadius = _outerRadius = 0.0f;
}

void MyCanvas::drawText(int x, int y, const char* text)
{
    glColor3ub(35, 35, 35);
    glRasterPos2i(x, static_cast<int>(_height) - y);
    while (*text) glutBitmapCharacter(GLUT_BITMAP_8_BY_13, *text++);
}

void MyCanvas::drawGrid()
{
    for (size_t i = 0; i < _grid.size(); ++i) {
        const GridPoint& point = _grid[i];
        if (point.selected) drawPoint(static_cast<GLint>(point.x), static_cast<GLint>(point.y), 25, 95, 220);
        else drawPoint(static_cast<GLint>(point.x), static_cast<GLint>(point.y), 155, 155, 155);
    }
}

void MyCanvas::display()
{
    clear();
    drawGrid();

    if (_mode == RasterizationMode) {
        if (_dragging) {
            glLineWidth(3.0f);
            drawCircle(_circleCenterX, _circleCenterY, _circleRadius, 25, 95, 220);
            glLineWidth(1.0f);
        } else if (_hasRasterizedCircle) {
            glLineWidth(3.0f);
            drawCircle(_circleCenterX, _circleCenterY, _circleRadius, 25, 95, 220);
            glLineWidth(1.0f);
            drawCircle(_circleCenterX, _circleCenterY, _innerRadius, 220, 55, 55);
            drawCircle(_circleCenterX, _circleCenterY, _outerRadius, 220, 55, 55);
        }
        drawText(10, 16, "PROBLEM 1 - CIRCLE RASTERIZATION | Drag: draw circle | 2: Best-fit mode | Esc: Exit");
    } else {
        if (_hasBestFit) {
            glLineWidth(2.5f);
            drawCircle(_fitCenterX, _fitCenterY, _fitRadius, 25, 95, 220);
            glLineWidth(1.0f);
        }
        drawText(10, 16, "PROBLEM 2 - BEST-FIT CIRCLE | Click points | G: fit | C: clear | 1: Rasterization | Esc: Exit");
    }
    drawText(10, static_cast<int>(_height) - 8, _status.c_str());
    swapBuffers();
}

int MyCanvas::findNearestGridPoint(int x, int y) const
{
    if (_grid.empty()) return -1;
    double bestDistanceSquared = std::numeric_limits<double>::max();
    int bestIndex = -1;
    for (size_t i = 0; i < _grid.size(); ++i) {
        const double dx = _grid[i].x - x;
        const double dy = _grid[i].y - y;
        const double distanceSquared = dx * dx + dy * dy;
        if (distanceSquared < bestDistanceSquared) {
            bestDistanceSquared = distanceSquared;
            bestIndex = static_cast<int>(i);
        }
    }
    const double threshold = 0.42 * (std::min)(_spacingX, _spacingY);
    return bestDistanceSquared <= threshold * threshold ? bestIndex : -1;
}

void MyCanvas::toggleGridPoint(int x, int y)
{
    const int index = findNearestGridPoint(x, y);
    if (index < 0) {
        _status = "Click closer to a grid point.";
        return;
    }
    _grid[index].selected = !_grid[index].selected;
    _hasBestFit = false;
    _status = _grid[index].selected ? "Point selected. Press G to fit a circle." : "Point deselected.";
}

void MyCanvas::rasterizeCircle()
{
    resetRasterization();
    const int selectedBySectorCount = CIRCLE_SEGMENTS;
    std::vector<int> sectorBest(selectedBySectorCount, -1);
    std::vector<double> sectorError(selectedBySectorCount, std::numeric_limits<double>::max());

    // Select the closest grid point to the ideal circumference in each angular sector.
    for (size_t i = 0; i < _grid.size(); ++i) {
        const double dx = _grid[i].x - _circleCenterX;
        const double dy = _grid[i].y - _circleCenterY;
        const double distance = std::sqrt(dx * dx + dy * dy);
        const double error = std::fabs(distance - _circleRadius);
        double angle = std::atan2(dy, dx);
        if (angle < 0) angle += 2.0 * PI_VALUE;
        int sector = static_cast<int>(angle * selectedBySectorCount / (2.0 * PI_VALUE));
        if (sector >= selectedBySectorCount) sector = selectedBySectorCount - 1;
        if (error < sectorError[sector]) {
            sectorError[sector] = error;
            sectorBest[sector] = static_cast<int>(i);
        }
    }

    const double tolerance = 0.78 * (std::min)(_spacingX, _spacingY);
    for (int sector = 0; sector < selectedBySectorCount; ++sector) {
        const int index = sectorBest[sector];
        if (index >= 0 && sectorError[sector] <= tolerance)
            _grid[index].selected = true;
    }

    double minimumRadius = std::numeric_limits<double>::max();
    double maximumRadius = 0.0;
    int selectedCount = 0;
    for (size_t i = 0; i < _grid.size(); ++i) {
        if (!_grid[i].selected) continue;
        const double dx = _grid[i].x - _circleCenterX;
        const double dy = _grid[i].y - _circleCenterY;
        const double distance = std::sqrt(dx * dx + dy * dy);
        minimumRadius = (std::min)(minimumRadius, distance);
        maximumRadius = (std::max)(maximumRadius, distance);
        ++selectedCount;
    }
    _hasRasterizedCircle = true;
    if (selectedCount == 0) {
        _innerRadius = _outerRadius = _circleRadius;
        _status = "No grid points fell within the rasterization tolerance; circle is still displayed.";
    } else {
        _innerRadius = static_cast<GLfloat>(minimumRadius);
        _outerRadius = static_cast<GLfloat>(maximumRadius);
        std::ostringstream message;
        message << "Rasterized " << selectedCount << " grid points. Red circles show selected-point min/max radii.";
        _status = message.str();
    }
}

bool MyCanvas::calculateBestFitCircle()
{
    std::vector<const GridPoint*> selected;
    for (size_t i = 0; i < _grid.size(); ++i)
        if (_grid[i].selected) selected.push_back(&_grid[i]);
    if (selected.size() < 3) {
        _hasBestFit = false;
        _status = "Select at least 3 non-collinear points before pressing G.";
        return false;
    }

    // Fit x*x + y*y + A*x + B*y + C = 0 using algebraic least squares.
    double sx = 0, sy = 0, sxx = 0, syy = 0, sxy = 0;
    double sz = 0, sxz = 0, syz = 0;
    for (size_t i = 0; i < selected.size(); ++i) {
        const double x = selected[i]->x;
        const double y = selected[i]->y;
        const double z = x * x + y * y;
        sx += x; sy += y; sxx += x * x; syy += y * y; sxy += x * y;
        sz += z; sxz += x * z; syz += y * z;
    }
    const double n = static_cast<double>(selected.size());
    double matrix[3][4] = {
        { n, sx, sy, -sz },
        { sx, sxx, sxy, -sxz },
        { sy, sxy, syy, -syz }
    };
    double solution[3];
    if (!solveThreeByThree(matrix, solution)) {
        _hasBestFit = false;
        _status = "Fit failed: selected points are collinear or numerically unstable.";
        return false;
    }
    const double c = solution[0];
    const double a = solution[1];
    const double b = solution[2];
    const double radiusSquared = (a * a + b * b) / 4.0 - c;
    if (radiusSquared <= 0.0 || !std::isfinite(radiusSquared)) {
        _hasBestFit = false;
        _status = "Fit failed: the calculated circle is not real or valid.";
        return false;
    }
    const double centerX = -a / 2.0;
    const double centerY = -b / 2.0;
    const double radius = std::sqrt(radiusSquared);
    if (!std::isfinite(centerX) || !std::isfinite(centerY) || !std::isfinite(radius)) {
        _hasBestFit = false;
        _status = "Fit failed: numerical validation failed.";
        return false;
    }
    _fitCenterX = static_cast<GLfloat>(centerX);
    _fitCenterY = static_cast<GLfloat>(centerY);
    _fitRadius = static_cast<GLfloat>(radius);
    _hasBestFit = true;
    std::ostringstream message;
    message << "Best-fit circle: center (" << static_cast<int>(_fitCenterX) << ", "
            << static_cast<int>(_fitCenterY) << "), radius " << static_cast<int>(_fitRadius) << ".";
    _status = message.str();
    return true;
}

void MyCanvas::onMouseButton(int button, int state, int x, int y)
{
    if (button != GLUT_LEFT_BUTTON) return;
    if (_mode == RasterizationMode) {
        if (state == GLUT_DOWN) {
            resetRasterization();
            _circleCenterX = static_cast<GLfloat>(x);
            _circleCenterY = static_cast<GLfloat>(y);
            _circleRadius = 0.0f;
            _dragging = true;
            _status = "Drag to set the radius; release the mouse to rasterize.";
        } else if (state == GLUT_UP && _dragging) {
            _dragging = false;
            const GLfloat dx = static_cast<GLfloat>(x) - _circleCenterX;
            const GLfloat dy = static_cast<GLfloat>(y) - _circleCenterY;
            _circleRadius = std::sqrt(dx * dx + dy * dy);
            rasterizeCircle();
        }
    } else if (state == GLUT_DOWN) {
        toggleGridPoint(x, y);
    }
    refresh();
}

void MyCanvas::onMouseMotion(int x, int y)
{
    if (_mode == RasterizationMode && _dragging) {
        const GLfloat dx = static_cast<GLfloat>(x) - _circleCenterX;
        const GLfloat dy = static_cast<GLfloat>(y) - _circleCenterY;
        _circleRadius = std::sqrt(dx * dx + dy * dy);
        refresh();
    }
}

void MyCanvas::onKeyboard(unsigned char key, int, int)
{
    if (key == 27) std::exit(0);
    if (key == '1') {
        _mode = RasterizationMode; _dragging = false; resetRasterization();
        _status = "Drag with the left mouse button to draw a circle.";
    } else if (key == '2') {
        _mode = BestFitMode; _dragging = false; resetGrid();
        _status = "Select at least 3 points, then press G to calculate the best-fit circle.";
    } else if (_mode == BestFitMode && (key == 'g' || key == 'G')) {
        calculateBestFitCircle();
    } else if (_mode == BestFitMode && (key == 'c' || key == 'C')) {
        resetGrid(); _status = "Grid cleared. Select points to fit another circle.";
    }
    refresh();
}
