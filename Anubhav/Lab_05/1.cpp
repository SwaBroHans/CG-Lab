#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

int winW = 1000, winH = 1000;
int rx, ry;

void init()
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, winW, 0.0, winH, -1.0, 1.0);
}

// Midpoint Ellipse Algorithm (Quarter: First Quadrant)
vector<pair<int, int>> getPoints()
{

    vector<pair<int, int>> points;

    double x = 0;
    double y = ry;

    double rx2 = rx * rx;
    double ry2 = ry * ry;

    // Initial decision parameter for Region 1
    double p1 = ry2 - (rx2 * ry) + (0.25 * rx2);

    // ---------- Region 1 ----------
    while (2 * ry2 * x <= 2 * rx2 * y)
    {
        points.push_back({(int)x, (int)y});

        if (p1 < 0)
        {
            x++;
            p1 = p1 + (2 * ry2 * x) + ry2;
        }
        else
        {
            x++;
            y--;
            p1 = p1 + (2 * ry2 * x) - (2 * rx2 * y) + ry2;
        }
    }

    // Initial decision parameter for Region 2
        double p2 = ry2 * (x + 0.5) * (x + 0.5) + rx2 * (y - 1) * (y - 1) - rx2 * ry2;

    // ---------- Region 2 ----------
    while (y >= 0)
    {
        points.push_back({(int)x, (int)y});

        if (p2 > 0)
        {
            y--;
            p2 = p2 - 2 * rx2 * y + rx2;
        }
        else
        {
            x++;
            y--;
            p2 = p2 + 2 * ry2 * x - 2 * rx2 * y + rx2;
        }
    }

    return points;
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 1.0, 1.0);
    glPointSize(3.0);

    vector<pair<int, int>> points = getPoints();

    glBegin(GL_POINTS);
    for (auto &pt : points)
    {
        glVertex2i(winW / 2 + pt.first, winW / 2 + pt.second);               // centered at (200,200)
        glVertex2i(winW / 2 + pt.first, winW / 2 + (-1 * pt.second));        // centered at (200,200) and 2nd Quadrant
        glVertex2i(winW / 2 + (-1 * pt.first), winW / 2 + pt.second);        // centered at (200,200) and 4th Quadrant
        glVertex2i(winW / 2 + (-1 * pt.first), winW / 2 + (-1 * pt.second)); // centered at (200,200) and 3rd Quadrant
    }
    glEnd();

    glFlush();
}

int main(int argc, char **argv)
{

    cout << "Enter rx : ";
    cin >> rx;
    cout << "Enter ry : ";
    cin >> ry;

    if (rx <= 0 || ry <= 0)
        return 1;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Midpoint Ellipse Drawing");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
