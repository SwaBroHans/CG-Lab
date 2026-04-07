#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

int winW = 700, winH = 700; // window size

void init()
{
	glClearColor(0.0, 0.0, 0.0, 0.0);
	glMatrixMode(GL_PROJECTION);
	glOrtho(0.0, winW, 0.0, winH, -1.0, 1.0);
}

// for circle centered at origin (0, 0)
// initial point taken as (0, r)
vector<vector<int>> getPoints(int r)
{
	int p = 1 - r; // p0
	int x = 0, y = r;
	vector<vector<int>> arr;
	arr.push_back({x, y});

	while (x < y)
	{
		if (p > 0)
		{
			p = p + 1 + 2 * (x + 1) - 2 * (y - 1);
			y = y - 1;
		}
		else
		{
			p = p + 1 + 2 * (x + 1);
		}
		x = x + 1;
		arr.push_back({x, y});
	}
	return arr;
}

void display()
{
	glClear(GL_COLOR_BUFFER_BIT);
	glColor3f(1.0, 0.46, 0.0);
	glPointSize(4.0);
	int r;
	cout << "Enter the radius : ";
	cin >> r;
	if (r <= 0)
		return;

	vector<vector<int>> points1 = getPoints(r);
	vector<vector<int>> points2 = getPoints(2 * r);
	vector<vector<int>> points3 = getPoints(5 * r);
	vector<vector<int>> points4 = getPoints(7 * r);

	vector<int> m = {1, -1};

	glBegin(GL_POINTS);
	for (auto &it : points1)
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				glVertex2i(200 + (m[i] * it[0]), 200 + (m[j] * it[1]));
				glVertex2i(200 + (m[i] * it[1]), 200 + (m[j] * it[0]));
			}
		}
	}
	for (auto &it : points2)
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				glVertex2i(200 + (m[i] * it[0]), 200 + (m[j] * it[1]));
				glVertex2i(200 + (m[i] * it[1]), 200 + (m[j] * it[0]));
			}
		}
	}
	for (auto &it : points3)
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				glVertex2i(200 + (m[i] * it[0]), 200 + (m[j] * it[1]));
				glVertex2i(200 + (m[i] * it[1]), 200 + (m[j] * it[0]));
			}
		}
	}
	for (auto &it : points4)
	{
		for (int i = 0; i < 2; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				glVertex2i(200 + (m[i] * it[0]), 200 + (m[j] * it[1]));
				glVertex2i(200 + (m[i] * it[1]), 200 + (m[j] * it[0]));
			}
		}
	}

	glEnd();
	glFlush();
}

int main(int argc, char **argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
	glutInitWindowSize(winW, winH);
	glutCreateWindow("Mid Point Circle Drawing");
	// glutFullScreen();
	init();
	glutDisplayFunc(display);
	glutMainLoop();
	return 0;
}
