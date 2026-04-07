#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

int ww = 500, wh = 500;

// Function to get pixel color
void getPixelColor(int x, int y, float color[3])
{
    glReadPixels(x, y, 1, 1, GL_RGB, GL_FLOAT, color);
}

// Function to set pixel color
void setPixelColor(int x, int y, float fillColor[3])
{
    glColor3f(fillColor[0], fillColor[1], fillColor[2]);
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
    glFlush();
}

// 8-connected Boundary Fill
void boundaryFill8(int x, int y, float fillColor[3], float boundaryColor[3])
{
    float currentColor[3];
    getPixelColor(x, y, currentColor);

    if ((currentColor[0] != boundaryColor[0] || currentColor[1] != boundaryColor[1] || currentColor[2] != boundaryColor[2]) &&
        (currentColor[0] != fillColor[0] || currentColor[1] != fillColor[1] || currentColor[2] != fillColor[2]))
    {
        setPixelColor(x, y, fillColor);

        // 8 directions
        boundaryFill8(x + 1, y, fillColor, boundaryColor);
        boundaryFill8(x - 1, y, fillColor, boundaryColor);
        boundaryFill8(x, y + 1, fillColor, boundaryColor);
        boundaryFill8(x, y - 1, fillColor, boundaryColor);
        //        boundaryFill8(x+1, y+1, fillColor, boundaryColor);
        //        boundaryFill8(x-1, y-1, fillColor, boundaryColor);
        //        boundaryFill8(x-1, y+1, fillColor, boundaryColor);
        //        boundaryFill8(x+1, y-1, fillColor, boundaryColor);
    }
}

// Draw a polygon (boundary)
void drawPolygon()
{
    glColor3f(1.0, 1.0, 1.0); // boundary color (white)
    glLineWidth(5.0);
    glBegin(GL_LINE_LOOP);
    glVertex2i(100, 100);
    glVertex2i(400, 100);
    glVertex2i(400, 400);
    glVertex2i(100, 400);
    glEnd();
}

// Mouse callback
void mouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN)
    {
        float fillColor[] = {1.0, 0.0, 0.0};     // red fill
        float boundaryColor[] = {1.0, 1.0, 1.0}; // white boundary

        // Convert from window coordinates to OpenGL coordinates
        int oglY = wh - y;

        boundaryFill8(x, oglY, fillColor, boundaryColor);
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    drawPolygon();
    glFlush();
}

void init()
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, ww, 0, wh);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(ww, wh);
    glutCreateWindow("Boundary Fill 8-Connected");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouse); // Register mouse callback
    glutMainLoop();

    return 0;
}
