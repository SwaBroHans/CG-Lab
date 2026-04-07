#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

int winW = 1500;
int winH = 1500;

/*
  init()
*/
void init()
{
    glClearColor(0.0, 0.0, 1.0, 0.0);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, winW, 0.0, winH);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

/*
  display()
*/
void display()
{
    glClear(GL_COLOR_BUFFER_BIT);

    glLineWidth(7.0);

    // Main frame (rectangle)
    glBegin(GL_LINE_LOOP);
        glVertex2i(300, 300);
        glVertex2i(300, 800);
        glVertex2i(600, 800);
        glVertex2i(600, 300);      
    glEnd();

    // Front roof (triangle)
    glBegin(GL_LINE_LOOP);
        glVertex2i(300, 800);
        glVertex2i(600, 800);
        glVertex2i(450, 1050);
    glEnd();

    // Side roof (parallelogram top)
    glBegin(GL_LINE_LOOP);
        glVertex2i(600, 800);    // back corner of main rectangle
        glVertex2i(750, 900);    // top of side roof
        glVertex2i(450, 1050);   // top of front roof
        glEnd();

    // Door (rectangle)
    glBegin(GL_LINE_STRIP);
        glVertex2i(400, 300);
        glVertex2i(400, 450);
        glVertex2i(500, 450);
        glVertex2i(500, 300);
    glEnd();

    // Parallelogram (side extension)
    glBegin(GL_LINE_LOOP);
        glVertex2i(600, 300);
        glVertex2i(750, 400);
        glVertex2i(750, 900); // height matches side roof top
        glVertex2i(600, 800);
    glEnd();

    // Window (small rectangle)
    glBegin(GL_LINE_LOOP);
        glVertex2i(350, 550);
        glVertex2i(350, 650);
        glVertex2i(450, 650);
        glVertex2i(450, 550);
    glEnd();

    glFlush();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(winW, winH);
    glutCreateWindow("House Drawing");

    init();
    glutDisplayFunc(display);

    glutMainLoop();
    return 0;
}

