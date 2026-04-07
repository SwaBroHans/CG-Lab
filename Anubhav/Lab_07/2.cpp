#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

const float pi = 3.141592653589793;

void init(){
    glClearColor(0.0 , 0.0 , 0.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0.0 , 500.0 , 0.0 , 500.0);
}

void display(){

    glClear(GL_COLOR_BUFFER_BIT);
    glLineWidth(4.0);

    int offset = 200;

    // Original triangle
    float points[3][2] = {{50, 50}, {100, 156}, {150, 50}};

    // -------------------- 1. ORIGINAL TRIANGLE --------------------
    glColor3f(1.0, 0.46, 0.0); // orange
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 3; i++){
        glVertex2f(points[i][0] + offset, points[i][1] + offset);
    }
    glEnd();

    // -------------------- 2. ROTATION ABOUT ORIGIN --------------------
    float rotated[3][2];

    for(int i = 0; i < 3; i++){
        float x = points[i][0];
        float y = points[i][1];

        rotated[i][0] = x * cos(pi/6) - y * sin(pi/6);
        rotated[i][1] = x * sin(pi/6) + y * cos(pi/6);
    }

    glColor3f(0.0, 1.0, 0.0); // green
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 3; i++){
        glVertex2f(rotated[i][0] + offset, rotated[i][1] + offset);
    }
    glEnd();

    // -------------------- 3. ROTATION ABOUT FIXED POINT --------------------
    float translated[3][2];
    float h = 100, k = 100; // fixed point

    // copy original points
    for(int i = 0; i < 3; i++){
        translated[i][0] = points[i][0];
        translated[i][1] = points[i][1];
    }

    for(int i = 0; i < 3; i++){
        float x = translated[i][0];
        float y = translated[i][1];

        // Step 1: shift to origin
        x = x - h;
        y = y - k;

        // Step 2: rotate
        float newX = x * cos(pi/6) - y * sin(pi/6);
        float newY = x * sin(pi/6) + y * cos(pi/6);

        // Step 3: shift back
        translated[i][0] = newX + h;
        translated[i][1] = newY + k;
    }

    glColor3f(1.0, 1.0, 1.0); // white
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 3; i++){
        glVertex2f(translated[i][0] + offset, translated[i][1] + offset);
    }
    glEnd();

    glFlush();
}

int main(int argc, char** argv) 
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Triangle Transformations");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
