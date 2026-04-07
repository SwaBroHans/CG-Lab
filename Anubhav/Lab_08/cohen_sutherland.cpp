#include <GL/glut.h>
#include <iostream>
using namespace std;

// Clipping rectangle boundaries
float x_min = 100, y_min = 100, x_max = 300, y_max = 300;

// Line endpoints (renamed to avoid conflict)
float x_start = 50, y_start = 50, x_end = 350, y_end = 350;

// Outcode bits
const int INSIDE = 0; // 0000
const int LEFT   = 1; // 0001
const int RIGHT  = 2; // 0010
const int BOTTOM = 4; // 0100
const int TOP    = 8; // 1000

// Function to compute outcode for a point (x, y)
int computeOutCode(float x, float y) {
    int code = INSIDE;
    if (x < x_min) code |= LEFT;
    else if (x > x_max) code |= RIGHT;
    if (y < y_min) code |= BOTTOM;
    else if (y > y_max) code |= TOP;
    return code;
}

// Cohen-Sutherland line clipping function
bool cohenSutherlandClip(float &x0, float &y0, float &x1, float &y1) {
    int outcode0 = computeOutCode(x0, y0);
    int outcode1 = computeOutCode(x1, y1);
    bool accept = false;

    while (true) {
        if (!(outcode0 | outcode1)) { // Both endpoints inside
            accept = true;
            break;
        } else if (outcode0 & outcode1) { // Trivially outside
            break;
        } else {
            float x, y;
            int outcodeOut = outcode0 ? outcode0 : outcode1;

            if (outcodeOut & TOP) {
                x = x0 + (x1 - x0) * (y_max - y0) / (y1 - y0);
                y = y_max;
            } else if (outcodeOut & BOTTOM) {
                x = x0 + (x1 - x0) * (y_min - y0) / (y1 - y0);
                y = y_min;
            } else if (outcodeOut & RIGHT) {
                y = y0 + (y1 - y0) * (x_max - x0) / (x1 - x0);
                x = x_max;
            } else if (outcodeOut & LEFT) {
                y = y0 + (y1 - y0) * (x_min - x0) / (x1 - x0);
                x = x_min;
            }

            if (outcodeOut == outcode0) {
                x0 = x; y0 = y;
                outcode0 = computeOutCode(x0, y0);
            } else {
                x1 = x; y1 = y;
                outcode1 = computeOutCode(x1, y1);
            }
        }
    }

    return accept;
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw original line (white)
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_LINES);
        glVertex2f(x_start, y_start);
        glVertex2f(x_end, y_end);
    glEnd();

    // Draw clipping rectangle (yellow)
    glColor3f(1.0, 1.0, 0.0);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x_min, y_min);
        glVertex2f(x_max, y_min);
        glVertex2f(x_max, y_max);
        glVertex2f(x_min, y_max);
    glEnd();

    // Draw clipped line (green)
    float cx0 = x_start, cy0 = y_start, cx1 = x_end, cy1 = y_end;
    if (cohenSutherlandClip(cx0, cy0, cx1, cy1)) {
        glColor3f(0.0, 1.0, 0.0);
        glBegin(GL_LINES);
            glVertex2f(cx0, cy0);
            glVertex2f(cx1, cy1);
        glEnd();
    }

    glFlush();
}

// OpenGL initialization
void init() {
    glClearColor(0,0,0,0);
    glColor3f(1.0,1.0,1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 500, 0, 500); // 2D orthographic projection
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500,500);
    glutCreateWindow("Cohen-Sutherland Line Clipping");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
