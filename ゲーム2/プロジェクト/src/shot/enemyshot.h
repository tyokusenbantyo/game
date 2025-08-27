#pragma once
#include <DxLib.h>
#include "../system/SoundManager.h"
#include "math.h"
#include "shotbase.h"
#define GROUND_RADIUS 3.0f			//素材の地面用のあたり判定
#define NPC_RADIUS 12.0f			//素材のNPC用の当たり判定
#define SHOT_Y 14.0f



class CEnemyShot :public CShotBase
{
private:

	float angle_correction = 1.57f;		//玉モデルの角度補正（もともとのモデルが横向きのためプレイヤーの方向に正確に向くための補正値)
public:
	//コンストラクタ・デストラクタ
	CEnemyShot();
	~CEnemyShot();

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

	void PlayerHitCalc();
};