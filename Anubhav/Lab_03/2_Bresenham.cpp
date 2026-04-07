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

    int dx = abs(x_end - x_start);
    int dy = abs(y_end - y_start);
    int sx = (x_end >= x_start) ? 1 : -1;
    int sy = (y_end >= y_start) ? 1 : -1;

    int x = x_start, y = y_start;

    glBegin(GL_POINTS);
    if (dx >= dy)
    { // slope < 1
        int p = 2 * dy - dx;
        for (int i = 0; i <= dx; i++)
        {
            glVertex2i(x, y);
            x += sx;
            if (p >= 0)
            {
                y += sy;
                p += 2 * dy - 2 * dx;
            }
            else
            {
                p += 2 * dy;
            }
        }
    }
    else
    { // slope >= 1
        int p = 2 * dx - dy;
        for (int i = 0; i <= dy; i++)
        {
            glVertex2i(x, y);
            y += sy;
            if (p >= 0)
            {
                x += sx;
                p += 2 * dx - 2 * dy;
            }
            else
            {
                p += 2 * dx;
            }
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
