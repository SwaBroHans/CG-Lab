#include <GL/glut.h>      
#include <bits/stdc++.h>   
using namespace std;

// Cube vertices: 8 points defining a cube in 3D space
vector<vector<int>> cube = { 
    {0, 0, 0},    // Vertex 0
    {40, 0, 0},   // Vertex 1
    {40, 40, 0},  // Vertex 2
    {0, 40, 0},   // Vertex 3
    {0, 0, 40},   // Vertex 4
    {40, 0, 40},  // Vertex 5
    {40, 40, 40}, // Vertex 6
    {0, 40, 40}   // Vertex 7
};

// Initialization function: called once at the start
void init() {
    glClearColor(0.0, 0.0, 0.0, 0.0); // Set background color to black (RGBA)
    
    glEnable(GL_DEPTH_TEST);           // Enable depth testing so closer objects appear in front
    
    glMatrixMode(GL_PROJECTION);       // Switch to projection matrix to set camera lens
    glLoadIdentity();                  // Reset projection matrix to identity (default)
    
    gluPerspective(90.0, 1.0, 1.0, 500.0); 
    // Set perspective projection:
    // 90.0     -> field of view (FOV) angle in degrees
    // 1.0      -> aspect ratio (width/height)
    // 1.0      -> near clipping plane
    // 500.0    -> far clipping plane
    
    glMatrixMode(GL_MODELVIEW);        // Switch to model-view matrix for object transformations
}

// Display function: called whenever the window needs to be redrawn
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); 
    // Clear the color buffer (screen) and depth buffer (for 3D)
    
    glLoadIdentity();  // Reset model-view matrix so transformations start fresh

    // Set camera position and orientation
    gluLookAt(
        100, 100, 100, // Camera position (x, y, z)
        0, 0, 0,       // Look-at point (center of scene)
        0, 1, 0        // Up vector along Y-axis
    );

    // Draw original cube
    glColor3f(1.0, 1.0, 1.0); 		// Set drawing color to white
    glLineWidth(4.0);          		// Set thickness of lines
    int offset = 20;            	// Offset to move cube away from origin for better view

    // Define cube edges (12 edges as pairs of vertices)
    vector<pair<int,int>> faces = 
    {
        {0,1}, {1,2}, {2,3}, {3,0},   // Bottom edges
        {4,5}, {5,6}, {6,7}, {7,4},   // Top edges
        {0,4}, {1,5}, {2,6}, {3,7}    // Vertical edges
    };

    glBegin(GL_LINES);  // Begin drawing lines
    for(int i = 0; i < faces.size(); i++) 
    {
        vector<int> v1 = cube[faces[i].first];   // First vertex of edge
        vector<int> v2 = cube[faces[i].second];  // Second vertex of edge
        
        // Specify 3D coordinates of the line endpoints
        glVertex3f(v1[0] + offset, v1[1] + offset, v1[2] + offset);
        glVertex3f(v2[0] + offset, v2[1] + offset, v2[2] + offset);
    }
    glEnd();  // Done drawing lines

    // Draw translated cube
    glColor3f(0.7, 1.0, 0.7); // Set color to green for translated cube
    int x = 20, y = 0, z = 0; // Translation vector along X, Y, Z
    glBegin(GL_LINES);
    for(int i = 0; i < faces.size(); i++) 
    {
        vector<int> v1 = cube[faces[i].first];
        vector<int> v2 = cube[faces[i].second];

        // Add translation vector to each vertex
        glVertex3f(v1[0] + offset + x, v1[1] + offset + y, v1[2] + offset + z);
        glVertex3f(v2[0] + offset + x, v2[1] + offset + y, v2[2] + offset + z);
    }
    glEnd();

    glFlush(); // Render everything to the screen immediately
}

// Main function: program entry point
int main(int argc, char** argv) 
{
    glutInit(&argc, argv);                         // Initialize GLUT library
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);   // Single buffer and RGB color
    glutInitWindowSize(500, 500);                  // Set window size
    glutCreateWindow("3D Cube Translation");       // Create window with title

    init();                                        // Call initialization function
    glutDisplayFunc(display);                      // Register display callback function
    glutMainLoop();                                // Enter main event loop (wait for events)
    return 0;
}
