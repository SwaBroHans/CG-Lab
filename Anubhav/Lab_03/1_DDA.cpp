#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

int winW = 20, winH = 20; // window size
int x_start, y_start, x_end, y_end;

void init()
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    glOrtho(0.0, winW, 0.0, winH, 1.0, -1.0);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 0.46, 0.0);
    glPointSize(3.0);

    int dx = x_end - x_start;
    int dy = y_end - y_start;

    double m; // slope
    if (dx != 0)
        m = (double)dy / dx;
    else
        m = 1e9; // vertical line

    glBegin(GL_POINTS);

    // Case 1: |slope| <= 1, increment x
    if (abs(m) <= 1)
    {
        int x = x_start;
        double y = y_start;

        int x_inc = (dx >= 0) ? 1 : -1; // direction

        while (x != x_end + x_inc)
        { // include last point
            glVertex2i(x, round(y));
            x += x_inc;
            y += m * x_inc;
        }
    }
    // Case 2: |slope| > 1, increment y
    else
    {
        double x = x_start;
        int y = y_start;

        int y_inc = (dy >= 0) ? 1 : -1; // direction
        double inv_m = 1.0 / m;

        while (y != y_end + y_inc)
        {
            glVertex2i(round(x), y);
            y += y_inc;
            x += inv_m * y_inc;
        }
    }

    glEnd();
    glFlush();
}

int main(int argc, char **argv)
{
    cout << "Enter End Point 1 (x y): ";
    cin >> x_start >> y_start;
    cout << "Enter End Point 2 (x y): ";
    cin >> x_end >> y_end;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("DDA Line Drawing (Textbook Method)");
    glutFullScreen();
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
