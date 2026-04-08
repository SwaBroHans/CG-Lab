#include <GL/glut.h>
#include <vector>

using namespace std;

// Cuboid vertices: 8 points defining a rectangular cuboid in 3D space
// Dimensions used here: Length (X) = 60, Height (Y) = 30, Depth (Z) = 20
vector<vector<int>> cuboid = {
    {0, 0, 0},    // Vertex 0 (Bottom-Left-Front)
    {60, 0, 0},   // Vertex 1 (Bottom-Right-Front)
    {60, 30, 0},  // Vertex 2 (Top-Right-Front)
    {0, 30, 0},   // Vertex 3 (Top-Left-Front)
    {0, 0, 20},   // Vertex 4 (Bottom-Left-Back)
    {60, 0, 20},  // Vertex 5 (Bottom-Right-Back)
    {60, 30, 20}, // Vertex 6 (Top-Right-Back)
    {0, 30, 20}   // Vertex 7 (Top-Left-Back)
};

// Initialization function: called once at the start
void init()
{
    glClearColor(0.0, 0.0, 0.0, 0.0); // Set background color to black (RGBA)

    glEnable(GL_DEPTH_TEST); // Enable depth testing so closer objects appear in front

    glMatrixMode(GL_PROJECTION); // Switch to projection matrix to set camera lens
    glLoadIdentity();            // Reset projection matrix to identity (default)

    gluPerspective(90.0, 1.0, 1.0, 500.0);
    // Set perspective projection:
    // 90.0     -> field of view (FOV) angle in degrees
    // 1.0      -> aspect ratio (width/height)
    // 1.0      -> near clipping plane
    // 500.0    -> far clipping plane

    glMatrixMode(GL_MODELVIEW); // Switch to model-view matrix for object transformations
}

// Display function: called whenever the window needs to be redrawn
void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    // Clear the color buffer (screen) and depth buffer (for 3D)

    glLoadIdentity(); // Reset model-view matrix so transformations start fresh

    // Set camera position and orientation
    gluLookAt(
        100, 100, 100, // Camera position (x, y, z)
        0, 0, 0,       // Look-at point (center of scene)
        0, 1, 0        // Up vector along Y-axis
    );

    // Draw original cuboid
    glColor3f(1.0, 1.0, 1.0); // Set drawing color to white
    glLineWidth(4.0);         // Set thickness of lines
    int offset = 20;          // Offset to move cuboid away from origin for better view

    // Define cuboid edges (12 edges as pairs of vertices)
    vector<pair<int, int>> faces =
        {
            {0, 1}, {1, 2}, {2, 3}, {3, 0}, // Front face edges
            {4, 5}, {5, 6}, {6, 7}, {7, 4}, // Back face edges
            {0, 4}, {1, 5}, {2, 6}, {3, 7}  // Connecting edges (depth)
        };

    glBegin(GL_LINES); // Begin drawing lines
    for (int i = 0; i < faces.size(); i++)
    {
        vector<int> v1 = cuboid[faces[i].first];  // First vertex of edge
        vector<int> v2 = cuboid[faces[i].second]; // Second vertex of edge

        // Specify 3D coordinates of the line endpoints
        glVertex3f(v1[0] + offset, v1[1] + offset, v1[2] + offset);
        glVertex3f(v2[0] + offset, v2[1] + offset, v2[2] + offset);
    }
    glEnd(); // Done drawing lines

    // Draw translated cuboid
    glColor3f(0.7, 1.0, 0.7); // Set color to green for translated cuboid
    int tx = 20, ty = 40, tz = -10; // Translation vector along X, Y, Z
    
    glBegin(GL_LINES);
    for (int i = 0; i < faces.size(); i++)
    {
        vector<int> v1 = cuboid[faces[i].first];
        vector<int> v2 = cuboid[faces[i].second];

        // Add translation vector to each vertex
        glVertex3f(v1[0] + offset + tx, v1[1] + offset + ty, v1[2] + offset + tz);
        glVertex3f(v2[0] + offset + tx, v2[1] + offset + ty, v2[2] + offset + tz);
    }
    glEnd();

    glFlush(); // Render everything to the screen immediately
}

// Main function: program entry point
int main(int argc, char **argv)
{
    glutInit(&argc, argv);                       // Initialize GLUT library
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB); // Single buffer and RGB color
    glutInitWindowSize(500, 500);                // Set window size
    glutCreateWindow("3D Cuboid Translation");   // Create window with title

    init();                   // Call initialization function
    glutDisplayFunc(display); // Register display callback function
    glutMainLoop();           // Enter main event loop (wait for events)
    return 0;
}