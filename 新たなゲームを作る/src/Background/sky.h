#pragma once
#include "math.h"
#include <DxLib.h>
#include "../Player/Player.h"

class CSky
{
private:
	//背景の初期化
	VECTOR vSkyPos;
	int iSkyHndl = -1;
	float skyrotate = 0.0f;
	CPlayer cPlayer;
public:
	CSky();
	~CSky();
	void Init();
	//データ関係のロード
	void Load();
	//データ関係の破棄
	void Delete();
	//終了処理
	void Exit();

	void Step(VECTOR pos);

	void Update();

	//描画処理
	void Draw();
};

