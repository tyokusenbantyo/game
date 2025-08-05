#include "calc.h"

int Calc::mouseX = 0;
int Calc::mouseY = 0;
int Calc::premouseX = 0;
int Calc::premouseY = 0;

void Calc::GetMouseNum(int* x, int* y) {
	premouseX = mouseX;
	premouseY = mouseY;
	GetMousePoint(&mouseX, &mouseY);


	if (mouseX <= 0)
	{
		SetMousePoint(SCREEN_SIZE_X / 2, mouseY);
		mouseX = SCREEN_SIZE_X / 2;
		premouseX += SCREEN_SIZE_X / 2;
	}

	if (mouseX >= SCREEN_SIZE_X - 2) {
		SetMousePoint(SCREEN_SIZE_X / 2, mouseY);
		mouseX = SCREEN_SIZE_X / 2;
		premouseX -= SCREEN_SIZE_X / 2;
	}

	if (mouseY <= 0)
	{
		SetMousePoint(mouseX, SCREEN_SIZE_Y / 2);
		mouseY = SCREEN_SIZE_Y / 2;
		premouseY += SCREEN_SIZE_Y / 2;
	}
	if (mouseY >= SCREEN_SIZE_X - 1)
	{
		SetMousePoint(mouseX, SCREEN_SIZE_Y / 2);
		mouseY = SCREEN_SIZE_Y / 2;
		premouseY -= SCREEN_SIZE_Y / 2;
	}
	*x = mouseX - premouseX;

	*y = mouseY - premouseY;
}

