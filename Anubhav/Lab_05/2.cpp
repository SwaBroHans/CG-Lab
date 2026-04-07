#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

int winW = 1000, winH = 1000;

void init() {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0.0, winW, 0.0, winH, -1.0, 1.0);
}

//Make a house
void house(int x, int y) 
{
    int width = winW / 8;
    int height = winW / 6;
    int roofHeight = height / 2;

    // House body (rectangle outline)
    glBegin(GL_LINE_LOOP);
        glVertex2i(x, y);
        glVertex2i(x + width, y);
        glVertex2i(x + width, y + height);
        glVertex2i(x, y + height);
    glEnd();

    // Roof (triangle outline)
    glBegin(GL_LINE_LOOP);
        glVertex2i(x, y + height);
        glVertex2i(x + width, y + height);
        glVertex2i(x + width/2, y + height + roofHeight);
    glEnd();
}

void fence(int startX, int y)
{
    int postHeight = 80;
    int gap = 40;

    // vertical posts
    for(int i = 0; i < 20; i++)
    {
        int x = startX + i * gap;
        glBegin(GL_LINES);
            glVertex2i(x, y);
            glVertex2i(x, y + postHeight);
        glEnd();
    }

    // horizontal bars
    glBegin(GL_LINES);
        glVertex2i(startX, y + 20);
        glVertex2i(startX + 19 * gap, y + 20);

        glVertex2i(startX, y + 50);
        glVertex2i(startX + 19 * gap, y + 50);
    glEnd();
}


void sun()
{
    int centerX = 850;
    int centerY = 850;
    int radius = 80;

    // circle outline
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 100; i++)
    {
        float angle = 2 * 3.1416 * i / 100;
        int x = centerX + radius * cos(angle);
        int y = centerY + radius * sin(angle);
        glVertex2i(x, y);
    }
    glEnd();

    // sun rays
    for(int i = 0; i < 12; i++)
    {
        float angle = 2 * 3.1416 * i / 12;
        int x1 = centerX + radius * cos(angle);
        int y1 = centerY + radius * sin(angle);
        int x2 = centerX + (radius + 40) * cos(angle);
        int y2 = centerY + (radius + 40) * sin(angle);

        glBegin(GL_LINES);
            glVertex2i(x1, y1);
            glVertex2i(x2, y2);
        glEnd();
    }
}


void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1.0, 1.0, 1.0); // white lines only

    int baseY = 250;
    
    house(50, baseY);
    house(350, baseY);
    house(650, baseY);

    fence(20, 200);
    sun();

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

