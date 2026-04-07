#include <GL/glut.h>   // Header file for OpenGL Utility Toolkit (GLUT)
#include <bits/stdc++.h>
using namespace std;

const float pi = 3.141592653589793;

void init(){
    // Set the background (clear) color to magenta (R=1, G=0, B=1)
    glClearColor(0.0 , 0.0 , 0.0, 0.0);

    // Set the current matrix mode to projection
    glMatrixMode(GL_PROJECTION);

    // Define a 2D orthographic projection
    // Left = 0, Right = 500, Bottom = 0, Top = 500
    gluOrtho2D(0.0 , 500.0 , 0.0 , 500.0);
}

void display(){

    glClear(GL_COLOR_BUFFER_BIT);
    glLineWidth(4.0);

    int offset = 200;

    // Original points
    int points[2][2] = {{0,0}, {0,125}};

    // -------------------- 1. ORIGINAL LINE --------------------
    glColor3f(1.0, 1.0, 1.0); // white
    glBegin(GL_LINE_STRIP);
    for(int i = 0; i < 2; i++){
        glVertex2i(points[i][0] + offset, points[i][1] + offset);
    }
    glEnd();

    // -------------------- 2. ROTATED LINE --------------------
    int rotated[2][2];
    rotated[0][0] = points[0][0];
    rotated[0][1] = points[0][1];

    int x = points[1][0], y = points[1][1];

    rotated[1][0] = x * cos(pi/6) - y * sin(pi/6);
    rotated[1][1] = x * sin(pi/6) + y * cos(pi/6);

    glColor3f(0.0, 1.0, 0.0); // green
    glBegin(GL_LINE_STRIP);
    for(int i = 0; i < 2; i++){
        glVertex2i(rotated[i][0] + offset, rotated[i][1] + offset);
    }
    glEnd();

    // -------------------- 3. TRANSLATED LINE --------------------
    int translated[2][2];

    // translate by (30,20)
    for(int i = 0; i < 2; i++){
        translated[i][0] = rotated[i][0] + 30;
        translated[i][1] = rotated[i][1] + 20;
    }

    glColor3f(1.0, 0.46, 0.0); // orange
    glBegin(GL_LINE_STRIP);
    for(int i = 0; i < 2; i++){
        glVertex2i(translated[i][0] + offset, translated[i][1] + offset);
    }
    glEnd();

    glFlush();
}


int main(int argc, char** argv) 
{

    // Initialize GLUT
    glutInit(&argc, argv);

    // Set display mode: single buffer and RGB color
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    // Set the window size to 500x500 pixels
    glutInitWindowSize(500, 500);

    // Create the window with title
    glutCreateWindow("Draw Point");

    // Call initialization function
    init();

    // Register the display callback function
    glutDisplayFunc(display);

    // Enter the GLUT event processing loop
    glutMainLoop();

    return 0;
}

