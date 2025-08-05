#pragma once
#include <DxLib.h>
#include "../Input/Input.h"

class CLoading
{
private:

	int Now_Graph_num;
public:
	//コンストラクタ・デストラクタ
	CLoading();
	~CLoading();

	void Init();
	void Init(VECTOR vPos, VECTOR vRot);
	//データ関係のロード
	void Load();
	//データ関係の破棄
	void Delete();
	//終了処理
	void Exit();
	//毎フレーム呼ぶ処理
	void Step();
	//描画処理
	void Draw(bool fadeflag);

	void Update();
};