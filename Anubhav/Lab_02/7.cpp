#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> points;

int winW = 500;
int winH = 500;

/*
  init()
*/
void init()
{
    glClearColor(0.0, 0.0, 1.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, winW, 0.0, winH);
}

/*
  display()
*/
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0, 0.5, 0.0);
    glLineWidth(4.0);

    glBegin(GL_LINE_LOOP);
    for (auto &p : points)
        glVertex2i(p[0], p[1]);
    glEnd();

    glFlush();
}

int main(int argc, char **argv)
{
    int n;
    cout << "Enter the number of sides : ";
    cin >> n;
    int cx = 250;
    int cy = 250;
    int r = 50;

    for (int i = 0; i < n; i++)
    {
        double angle = (2.0 * M_PI * i) / n;
        int x = cx + r * cos(angle);
        int y = cy + r * sin(angle);
        points.push_back({x, y});
    }

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Click to Draw Points");

    init();
    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}
