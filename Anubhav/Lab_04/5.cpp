#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

int winW = 1000, winH = 1000;

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0); // white background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, winW, 0.0, winH, -1.0, 1.0);
}

// Midpoint Circle Algorithm
vector<vector<int>> getPoints(int r) {
    int p = 1 - r;
    int x = 0, y = r;
    vector<vector<int>> arr;
    arr.push_back({x,y});
    
    while(x < y) {
        if(p >= 0) {
            y--;
            p = p + 2*x + 1 - 2*y;
        } else {
            p = p + 2*x + 1;
        }
        x++;
        arr.push_back({x,y});
    }
    return arr;
}

void printRing(int cx, int cy, int r, vector<double> &color)
{
    glColor3f(color[0], color[1], color[2]);
    glPointSize(3.0);

    vector<vector<int>> points = getPoints(r);
    vector<int> m = {1,-1};

    glBegin(GL_POINTS);
    for(auto &it : points) {
        for(int i = 0;i<2;i++) {
            for(int j = 0;j<2;j++) {
                glVertex2i(cx + (m[i] * it[0]), cy + (m[j] * it[1]));
                glVertex2i(cx + (m[i] * it[1]), cy + (m[j] * it[0]));
            }
        }
    }
    glEnd();
}

void display() {

    glClear(GL_COLOR_BUFFER_BIT);

    int r = 100;

    vector<double> blue   = {0.0, 0.0, 1.0};
    vector<double> black  = {0.0, 0.0, 0.0};
    vector<double> red    = {1.0, 0.0, 0.0};
    vector<double> yellow = {1.0, 1.0, 0.0};
    vector<double> green  = {0.0, 1.0, 0.0};

    // Top row
    printRing(300, 600, r, blue);
    printRing(525, 600, r, black);
    printRing(750, 600, r, red);

    // Bottom row
    printRing(425, 500, r, yellow);
    printRing(650, 500, r, green);

    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("Olympic Rings - Midpoint Circle");

    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}

