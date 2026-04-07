#include <graphics.h>
// #include <GLUT.h>
#include <bits/stdc++.h>
using namespace std;

int main()
{
	int gd = DETECT, gm, color;
	initgraph(&gd, &gm, "");
	putpixel(85, 35, GREEN);
	putpixel(30, 40, RED);
	putpixel(115, 50, YELLOW);
	putpixel(120, 60, CYAN);
	putpixel(200, 90, BLUE);
	putpixel(85, 110, WHITE);
	putpixel(125, 85, LIGHTBLUE);
	putpixel(215, 55, LIGHTGREEN);
	putpixel(125, 35, YELLOW);
	putpixel(175, 75, RED);
	setcolor(ORANGE);
	circle(85, 35, 6);
	floodfill(85, 35, ORANGE);
	getch();
	closegraph();
	return 0;
}
