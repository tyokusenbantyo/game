#pragma once
#include "TitleScene.h"
#include "PlayScene.h"
#include "Result.h"
#include "ClearScene.h"
#include "../system/SoundManager.h"


class SceneManager
{
private:

	int iset;

public:
	SceneBase* scenebase;
	//コンストラクタ・デストラクタ
	SceneManager();
	~SceneManager();

	//繰り返し行う処理
	int Loop();
	//描画処理
	void Draw();

	bool GetENDFlug();
};