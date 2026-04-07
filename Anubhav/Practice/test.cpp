#include <bits/stdc++.h>
#include <GL/glut.h>
using namespace std;

double rx, ry;

void init()
{
    glClearColor(0.0, 0.0, 0.0, 0.0); // Set background color
    glMatrixMode(GL_PROJECTION);      // Set the projection matrix
    glLoadIdentity();
    gluOrtho2D(0.0, 500.0, 0.0, 500.0); // Define a 2D orthographic projection
}

vector<vector<int>> getPoints()
{
    double x = 0, y = ry;
    double rx2 = rx * rx, ry2 = ry * ry;
    vector<vector<int>> arr;

    //    arr.push_back({0, (int)y});
    double p1 = ry2 - (rx2 * ry) + (0.25 * rx2);

    while (ry2 * x <= rx2 * y)
    {
        arr.push_back({(int)x, (int)y});

        if (p1 < 0)
        {
            x++;
            p1 += (2 * x * ry2) + ry2;
        }
        else
        {
            x++;
            y--;
            p1 += (2 * x * ry2) - (2 * y * rx2) + ry2;
        }
    }

    double p2 = ry2 * (x + 0.5) * (x + 0.5) + rx2 * (y - 1) * (y - 1) - rx2 * ry2;

    while (y >= 0)
    {
        arr.push_back({(int)x, (int)y});

        if (p2 > 0)
        {
            y--;
            p2 = p2 - (2 * y * rx2) + rx2;
        }
        else
        {
            x++;
            y--;
            p2 += (2 * x * ry2) - (2 * y * rx2) + rx2;
        }
    }

    return arr;
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT); // Clear the screen
    glPointSize(4.0);
    glColor3f(1.0, 0.46, 0.0);

    vector<vector<int>> points = getPoints();
    vector<int> m = {1, -1};

    glBegin(GL_POINTS); // Begin drawing
    for (auto &p : points)
    {
        for (int i = 0; i < 2; i++)
        {
            for (int j = 0; j < 2; j++)
            {
                glVertex2i(200 + (m[i] * p[0]), 200 + (m[j] * p[1]));
                // glVertex2i(200 + (m[i] * p[1]), 200 + (m[j] * p[0]));
            }
        }
    }
    glEnd();   // End
    glFlush(); // Ensure everything is rendered
}

int main(int argc, char **argv)
{
    cout << "Enter Radius Rx: ";
    cin >> rx;
    cout << "Enter Radius Ry: ";
    cin >> ry;

    glutInit(&argc, argv);                       // Initialize GLUT
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB); // Set display mode
    glutInitWindowSize(500, 500);                // Set the window size
    glutCreateWindow("Practising GLUT");         // Create a window

    init();                   // Call the initialization function
    glutDisplayFunc(display); // Register the display function
    // glutMouseFunc(mouseFunction);
    glutMainLoop(); // Enter the main event loop
    return 0;
}