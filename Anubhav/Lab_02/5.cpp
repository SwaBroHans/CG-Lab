#include <GL/glut.h>   // Header file for OpenGL Utility Toolkit (GLUT)
#include <bits/stdc++.h>
using namespace std;


/*
  init()
  This function initializes OpenGL settings.
*/
void init(){
    // Set the background (clear) color to magenta (R=1, G=0, B=1)
    glClearColor(0.0 , 0.0 , 1.0, 0.0);

    // Set the current matrix mode to projection
    glMatrixMode(GL_PROJECTION);

    // Define a 2D orthographic projection
    // Left = 0, Right = 500, Bottom = 0, Top = 500
    gluOrtho2D(0.0 , 500.0 , 0.0 , 500.0);
}

/*
  display()
  This function contains the drawing code.
  It is called whenever the window needs to be redrawn.
*/
void display(){

    // Clear the color buffer (fills window with background color)
    glClear(GL_COLOR_BUFFER_BIT);

    // Set drawing color to orange (R=1, G=0.46, B=0)
    glColor3f(1.0 , 1.0 , 0.0);

    // Set the width of line
    glLineWidth(5.0);

    //int points[3][2] = {{50,100}, {75,150}, {100, 100}};
    

    int n;
    cout << "Enter Number of Points : " << endl;
    cin >> n;
    vector<vector<int>> points(n, vector<int> (2, 0));
    for(int i = 0;i<n;i++)
    {
    	cout << "Enter point " << i+1 << " : ";
    	for(int j = 0;j<2;j++)
    	{
    		cin >> points[i][j];
    	}
    }
	
    // Begin drawing points
    glBegin(GL_LINE_STRIP);
	for(int i = 0;i<n;i++)
	{
		glVertex2i(points[i][0], points[i][1]);
	}

    // End drawing points
    glEnd();

    // Force execution of OpenGL commands
    glFlush();
}

/*
  main()
  Entry point of the program.
*/
int main(int argc, char** argv) 
{
    // Initialize GLUT
    glutInit(&argc, argv);

    // Set display mode: single buffer and RGB color
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    // Set the window size to 500x500 pixels
    glutInitWindowSize(1500, 1500);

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

