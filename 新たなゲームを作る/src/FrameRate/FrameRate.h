#pragma once
#include "DxLib.h"

//設定フレームレート
#define FRAME_RATE (80)

//１フレームの時間(ミリ秒)
#define FRAME_TIME (1000/FRAME_RATE)


//フレームレートクラス
class FrameRate {
private:

	int currentTime;
	int lastFrameTime;
	int count;
	int calcFpsTime;
	float fps;

public:

	//コンストラクタ
	FrameRate() {
		currentTime=0;
		lastFrameTime=0;
		count=0;
		calcFpsTime=0;
		fps=0;

	}

	//通常処理
	void Step();

	//ループさせるか
	bool Play();

	//FPS計算
	void CalcFps();

	//FPS表示
	void DrawCalc();

};