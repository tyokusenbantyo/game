#pragma once

#include <DxLib.h>
#include "../Input/Input.h"
#include "../material/MaterialBase.h"



class CMaterial_robo :public CMaterialBase
{
public:
	//コンストラクタ・デストラクタ
	CMaterial_robo();
	~CMaterial_robo();

	//初期化
	void Init();

	//データロード
	void Load(int modelhndl);
	//終了処理
	void Exit();
	//毎フレーム呼ぶ処理
	void Step();
	//描画処理
	void Draw();

};