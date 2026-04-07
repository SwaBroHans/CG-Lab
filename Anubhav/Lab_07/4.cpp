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

    int offsetX = 100;  // shift for visibility
    int offsetY = 100;

    // -------------------- RECTANGLE (HOUSE) --------------------
    float rect[4][2] = {
        {0,0}, {120,0}, {120,180}, {0,180}
    };

    // Translate rectangle so left edge at x = 100
    float tx = 100, ty = 0;

    glColor3f(0.0, 1.0, 0.0); // green
    glBegin(GL_LINE_LOOP);
    for(int i = 0; i < 4; i++){
        glVertex2f(rect[i][0] + tx + offsetX,
                   rect[i][1] + ty + offsetY);
    }
    glEnd();

    // -------------------- TRIANGLE (ROOF) --------------------
	float tri[3][2] = {
		{0,0}, {120,0}, {60,60}
	};

	// Rectangle center
	float rectCenterX = tx + 60;

	// Triangle center
	float triCenterX = 60;

	float shiftX = rectCenterX - triCenterX;
	float shiftY = 180; // top of rectangle	

	glColor3f(1.0, 0.0, 0.0); // red
	glBegin(GL_LINE_LOOP);
	for(int i = 0; i < 3; i++){
		glVertex2f(tri[i][0] + shiftX + offsetX,
		           tri[i][1] + shiftY + offsetY);
	}
	glEnd();

    glFlush();
}

int main(int argc, char** argv) 
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("House Transformation");

    init();
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
