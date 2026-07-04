#include<graphics.h>
#include<conio.h>

void initialize()
{
	initwindow(1366,768, "Graphics Test");

	setcolor(WHITE);
	rectangle(50, 50, 550, 350);

	setcolor(RED);
	circle(150, 150, 60);

	setcolor(GREEN);
	line(300, 100, 500, 300);

	setcolor(YELLOW);
	settextstyle(BOLD_FONT, HORIZ_DIR, 2);
	outtextxy(200, 300, "It works!");

	getch();
	closegraph();
}