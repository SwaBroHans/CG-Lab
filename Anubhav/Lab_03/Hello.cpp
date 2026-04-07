#include <GL/glut.h>
#include <vector>
#include <cmath>
using namespace std;

// Window size
int winW = 800, winH = 600;

// Point and Line structures
struct Point { int x, y; };
struct Line { Point p1, p2; };

// Scale factor and letter spacing
int scale = 20;
int spacing = 6;

// HELLO letter segments (5x7 grid, scaled and fixed L)
vector<Line> HELLO = {
    // H
    {{0,0},{0,6}}, {{4,0},{4,6}}, {{0,3},{4,3}},
    // E
    {{6,0},{6,6}}, {{6,0},{10,0}}, {{6,3},{9,3}}, {{6,6},{10,6}},
    // L (fixed vertical on left)
    {{12,0},{12,6}}, {{12,0},{16,0}},
    // L (fixed vertical on left)
    {{18,0},{18,6}}, {{18,0},{22,0}},
    // O
    {{24,0},{24,6}}, {{24,6},{28,6}}, {{28,6},{28,0}}, {{28,0},{24,0}}
};

// Initialize OpenGL
void init() {
    glClearColor(0.0, 0.0, 0.0, 0.0);  // Black background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, winW, 0.0, winH, -1.0, 1.0);
}

// Bresenham line drawing with step to space points (creates dotted effect)
void drawLine(int x_start, int y_start, int x_end, int y_end, int step=4) {
    int dx = abs(x_end - x_start);
    int dy = abs(y_end - y_start);
    int sx = (x_end >= x_start) ? 1 : -1;
    int sy = (y_end >= y_start) ? 1 : -1;
    int x = x_start, y = y_start;

    glBegin(GL_POINTS);
    if (dx >= dy) {  // slope < 1
        int p = 2*dy - dx;
        for (int i = 0; i <= dx; i++) {
            if (i % step == 0)
                glVertex2i(x, y);
            x += sx;
            if (p >= 0) { y += sy; p += 2*dy - 2*dx; }
            else p += 2*dy;
        }
    } else {  // slope >= 1
        int p = 2*dx - dy;
        for (int i = 0; i <= dy; i++) {
            if (i % step == 0)
                glVertex2i(x, y);
            y += sy;
            if (p >= 0) { x += sx; p += 2*dx - 2*dy; }
            else p += 2*dx;
        }
    }
    glEnd();
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1.0, 0.46, 0.0);
    glPointSize(5.0);

    for (auto line : HELLO) {
        int x1 = line.p1.x * scale + spacing;
        int y1 = line.p1.y * scale + spacing;
        int x2 = line.p2.x * scale + spacing;
        int y2 = line.p2.y * scale + spacing;

        drawLine(x1, y1, x2, y2, 8);  // step=8 for better dotted spacing
    }

    glFlush();
}


// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("HELLO using Bresenham Line Algorithm");
	glutFullScreen();
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}

