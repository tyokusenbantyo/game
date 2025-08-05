#pragma once
#include "math.h"
#include <DxLib.h>

class Background
{
private:
	//背景の初期化
	VECTOR m_vGroundPos;
	int m_iGroundHndl = -1;
public:
	Background();
	~Background();
	void Init();
	//データ関係のロード
	void Load();
	//データ関係の破棄
	void Delete();
	//終了処理
	void Exit();

	void Update();

	//描画処理
	void Draw();
};

