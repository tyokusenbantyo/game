#include "FrameRate.h"

void FrameRate::Step() {

	Sleep(1);

	currentTime = GetNowCount();

	if (calcFpsTime == 0.0f) {
		fps = (float)FRAME_RATE;
	}

	
}

bool FrameRate::Play() {

	if (currentTime - lastFrameTime >= FRAME_TIME) {
		lastFrameTime = currentTime;
		count++;
		return true;
	}
	else {
		return false;
	}

}

void FrameRate::CalcFps() {

		int difTime = currentTime - calcFpsTime;


		if (difTime > 1000) {
			float frameCount = (float)(count * 1000.0f);


			fps = frameCount / difTime;

			count = 0;
			calcFpsTime = currentTime;
		}

}

void FrameRate::DrawCalc() {
	unsigned int color = GetColor(255, 30, 30);
	//DrawFormatString(920, 0, color, "FPS[%.2f]",fps);
}
