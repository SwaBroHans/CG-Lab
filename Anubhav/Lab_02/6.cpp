#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> points;

int winW = 500;
int winH = 500;

void init()
{
    glClearColor(0.0, 0.0, 1.0, 0.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, winW, 0.0, winH);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0, 0.5, 0.0);
    glPointSize(10.0);

    glBegin(GL_POINTS);
    for (auto &p : points)
        glVertex2i(p[0], p[1]);
    glEnd();

    glFlush();
}

void mouseFunction(int button, int state, int x, int y)
{
    // Only act on left button press
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN)
        return;

    // Convert window coordinates → OpenGL coordinates
    int oglX = x;
    int oglY = winH - y;

    // Store the point
    points.push_back({oglX, oglY});

    // Request redraw
    glutPostRedisplay();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Click to Draw Points");

    init();
    glutDisplayFunc(display);
    glutMouseFunc(mouseFunction);

    glutMainLoop();
    return 0;
}
