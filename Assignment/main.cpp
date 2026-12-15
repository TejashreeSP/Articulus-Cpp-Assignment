#include "MyCanvas.h"

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    MyCanvas* canvas = new MyCanvas();
    canvas->create(700, 700, "Articulus - C++ Circle Algorithms");
    glutMainLoop();
    return 0;
}
