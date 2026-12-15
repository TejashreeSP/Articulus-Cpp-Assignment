#ifndef MyCanvas_h
#define MyCanvas_h

#include "Canvas.h"
#include <vector>

class MyCanvas : public Canvas
{
public:
    MyCanvas();
    virtual ~MyCanvas();
    void display() override;
    void onKeyboard(unsigned char key, int x, int y) override;
    void onMouseButton(int button, int state, int x, int y) override;
    void onMouseMotion(int x, int y) override;

private:
    struct GridPoint { GLfloat x, y; bool selected; };
    enum Mode { RasterizationMode, BestFitMode };

    Mode _mode;
    std::vector<GridPoint> _grid;
    GLfloat _spacingX, _spacingY;

    bool _dragging;
    bool _hasRasterizedCircle;
    GLfloat _circleCenterX, _circleCenterY, _circleRadius;
    GLfloat _innerRadius, _outerRadius;

    bool _hasBestFit;
    GLfloat _fitCenterX, _fitCenterY, _fitRadius;
    std::string _status;

    void rebuildGrid();
    void resetGrid();
    void resetRasterization();
    void rasterizeCircle();
    int findNearestGridPoint(int x, int y) const;
    void toggleGridPoint(int x, int y);
    bool calculateBestFitCircle();
    void drawText(int x, int y, const char* text);
    void drawGrid();
};

#endif // MyCanvas_h
