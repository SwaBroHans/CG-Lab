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

// 8-connected Flood Fill
void floodFill8(int x, int y, float fillColor[3], float targetColor[3]) 
{
    float currentColor[3];
    getPixelColor(x, y, currentColor);

    // Fill only if current pixel has the target color
    if (currentColor[0] == targetColor[0] &&
        currentColor[1] == targetColor[1] &&
        currentColor[2] == targetColor[2]) 
    {
        setPixelColor(x, y, fillColor);

        // 8 directions
        floodFill8(x + 1, y, fillColor, targetColor);
        floodFill8(x - 1, y, fillColor, targetColor);
        floodFill8(x, y + 1, fillColor, targetColor);
        floodFill8(x, y - 1, fillColor, targetColor);
        floodFill8(x + 1, y + 1, fillColor, targetColor);
        floodFill8(x - 1, y + 1, fillColor, targetColor);
        floodFill8(x + 1, y - 1, fillColor, targetColor);
        floodFill8(x - 1, y - 1, fillColor, targetColor);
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

void display() 
{
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw the polygon boundary
    drawPolygon();

    // Step 1: Pre-fill the polygon with blue
    glColor3f(0.0, 0.0, 1.0); // blue
    glBegin(GL_POLYGON);
        glVertex2i(100, 100);
        glVertex2i(400, 100);
        glVertex2i(400, 400);
        glVertex2i(100, 400);
    glEnd();
    glFlush();

    // Step 2: Set the fill and target colors
    float fillColor[] = {1.0, 0.0, 0.0};     // red (color to fill with)
    float targetColor[] = {0.0, 0.0, 1.0};   // blue (pre-filled target)

    // Step 3: Seed point inside polygon
    floodFill8(250, 250, fillColor, targetColor);

    glFlush();
}

void init() 
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, ww, 0, wh);
}

int main(int argc, char** argv) 
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(ww, wh);
    glutCreateWindow("Flood Fill 8-Connected");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
