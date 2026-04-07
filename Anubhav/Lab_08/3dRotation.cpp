#include <GL/glut.h>
#include <vector>
#include <cmath>
using namespace std;

// Pyramid vertices
vector<vector<float>> pyramid = {
    {0, 0, 0},    // Base vertex 0
    {40, 0, 0},   // Base vertex 1
    {40, 0, 40},  // Base vertex 2
    {0, 0, 40},   // Base vertex 3
    {20, 60, 20}  // Apex vertex 4
};

// Function to draw pyramid edges
void drawPyramid(const vector<vector<float>>& verts) {
    vector<pair<int,int>> edges = {
        {0,1},{1,2},{2,3},{3,0},  // Base edges
        {0,4},{1,4},{2,4},{3,4}   // Side edges
    };

    glBegin(GL_LINES);
    for(auto e : edges){
        glVertex3f(verts[e.first][0], verts[e.first][1], verts[e.first][2]);
        glVertex3f(verts[e.second][0], verts[e.second][1], verts[e.second][2]);
    }
    glEnd();
}

// OpenGL initialization
void init() {
    glClearColor(0,0,0,0);
    glEnable(GL_DEPTH_TEST);           // Enable depth testing
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1.0, 1.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(100,100,100, 20,30,20, 0,1,0);

    // Draw original pyramid (white)
    glColor3f(1.0,1.0,1.0);
    drawPyramid(pyramid);

    // Draw manually rotated pyramid (red)
    glColor3f(1.0,0.3,0.3);

    float theta = 45.0;                  // rotation angle in degrees
    float rad = theta * M_PI / 180.0;    // convert to radians

    vector<vector<float>> rotatedPyramid = pyramid;

    // Manual X-axis rotation
    for(auto &v : rotatedPyramid){
        float x_new = v[0];                             // x' = x
        float y_new = v[1]*cos(rad) - v[2]*sin(rad);   // y' = y*cos - z*sin
        float z_new = v[1]*sin(rad) + v[2]*cos(rad);   // z' = y*sin + z*cos
        v[0] = x_new;
        v[1] = y_new;
        v[2] = z_new;
    }

    drawPyramid(rotatedPyramid);

    glFlush();
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500,500);
    glutCreateWindow("3D Pyramid Rotation About X-axis (Manual)");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
