#pragma once
#include <DxLib.h>
#include "../system/SoundManager.h"
#include "math.h"
#include "shotbase.h"

#define GROUND_RADIUS 3.0f			//素材の地面用のあたり判定
#define NPC_RADIUS 12.0f			//素材のNPC用の当たり判定
#define SHOT_Y 14.0f



class CShot2 :public CShotBase
{
public:
	//コンストラクタ・デストラクタ
	CShot2();
	~CShot2();

	//初期化
	void Init();

	//データロード
	void Load(int modelHndl);
	//終了処理
	void Exit();
	//毎フレーム呼ぶ処理
	void Step();
	//描画処理
	void Draw();

	//当たり判定系-----------------------------------
	void PlayerHitCalc();
}; 
