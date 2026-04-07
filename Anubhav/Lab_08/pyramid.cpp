#include <GL/glut.h>
#include <vector>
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

// Initialize OpenGL
void init() {
    glClearColor(0,0,0,0);
    glEnable(GL_DEPTH_TEST);  // Enable depth buffer
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1.0, 1.0, 500.0);
    glMatrixMode(GL_MODELVIEW);
}

// Display function
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(100,100,100, 20,30,20, 0,1,0);  // Camera

    // Draw original pyramid (white)
    glColor3f(1.0,1.0,1.0);
    glLineWidth(3.0);
    drawPyramid(pyramid);

    // Draw scaled pyramid (green)
    glColor3f(0.3,1.0,0.5);
    
    vector<vector<float>> scaledPyramid = pyramid;
    float sx = 0.5, sy = 1.55, sz = 1.25; // Scaling factors
    
    // Scale around origin (0,0,0)
    for(auto &v : scaledPyramid){
        v[0] *= sx;
        v[1] *= sy;
        v[2] *= sz;
    }
    drawPyramid(scaledPyramid);

    glFlush();
}

// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(500,500);
    glutCreateWindow("3D Pyramid Scaling");
    init();
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
