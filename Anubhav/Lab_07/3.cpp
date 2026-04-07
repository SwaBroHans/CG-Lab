#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

void init(){
    glClearColor(0.0 , 0.0 , 0.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0.0 , 500.0 , 0.0 , 500.0);
}

void display(){

    glClear(GL_COLOR_BUFFER_BIT);
    glLineWidth(3.0);

    // Original line
    float points[2][2] = {{300, 270}, {290, 425}};

    // Axis positions (center of screen)
    float x_axis = 250;
    float y_axis = 250;

    // -------------------- 1. ORIGINAL LINE --------------------
    glColor3f(1.0, 1.0, 1.0); // white
    glBegin(GL_LINE_STRIP);
    for(int i = 0; i < 2; i++){
        glVertex2f(points[i][0], points[i][1]);
    }
    glEnd();

    // -------------------- 2. REFLECTION ABOUT X-AXIS --------------------
    float reflectX[2][2];

    for(int i = 0; i < 2; i++){
        reflectX[i][0] = points[i][0];
        reflectX[i][1] = 2 * x_axis - points[i][1];  // reflect y
    }

    glColor3f(1.0, 0.46, 0.0); // orange
    glBegin(GL_LINE_STRIP);
    for(int i = 0; i < 2; i++){
        glVertex2f(reflectX[i][0], reflectX[i][1]);
    }
    glEnd();

    // -------------------- 3. REFLECTION ABOUT Y-AXIS --------------------
    float reflectY[2][2];

    for(int i = 0; i < 2; i++){
        reflectY[i][0] = 2 * y_axis - reflectX[i][0]; // reflect x
        reflectY[i][1] = reflectX[i][1];
    }

    glColor3f(0.0, 1.0, 0.0); // green
    glBegin(GL_LINE_STRIP);
    for(int i = 0; i < 2; i++){
        glVertex2f(reflectY[i][0], reflectY[i][1]);
    }
    glEnd();

    // -------------------- DRAW AXES --------------------
    glColor3f(0.5, 0.5, 0.5);

    // X-axis
    glBegin(GL_LINES);
    glVertex2f(0, x_axis);
    glVertex2f(500, x_axis);
    glEnd();

    // Y-axis
    glBegin(GL_LINES);
    glVertex2f(y_axis, 0);
    glVertex2f(y_axis, 500);
    glEnd();

    glFlush();
}

int main(int argc, char** argv) 
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Reflection of Line");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
