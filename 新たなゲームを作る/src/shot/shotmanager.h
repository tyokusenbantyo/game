#pragma once
#include "shot.h"
#include "shot2.h"
#include "shot3.h"
#include "shot4.h"
#include "enemyshot.h"
#include "../field/field.h"

#define PL_SHOT_NUM (100)

#define GROUND_RADIUS 3.0f			//素材の地面用のあたり判定
#define NPC_RADIUS 12.0f			//素材のNPC用の当たり判定
#define SHOT_Y 14.0f
constexpr float SHOTDECISION[4] = { 8.0f,5.0f,10.0f,4.0f };
//定義関連
static const char PLSHOT_MODEL_PATH[] = { "model/material/Material.mv1" };
//定義関連
static const char PLSHOT_MODEL_PATH2[] = { "model/material/Material2.mv1" };
//定義関連
static const char PLSHOT_MODEL_PATH3[] = { "model/material/Material3.mv1" };
//定義関連
static const char PLSHOT_MODEL_PATH4[] = { "model/material/Material4.mv1" };
//定義関連
static const char ENEMY_SHOT_MODEL_PATH[] = { "model/enemy/mob3_weapon.mv1" };

class ShotManager
{
private:
	int ShotModel[5];
public:
	CShotBase* shotbase[PL_SHOT_NUM+1];
	//コンストラクタ・デストラクタ
	ShotManager();
	~ShotManager();

	//初期化
	void Init();
	//データロード
	void Load();
	//終了処理
	void Exit();
	//繰り返し行う処理
	void Step(CField& cfield);
	//描画処理
	void Draw(int materialmode);

	//プレイヤーのショットリクエスト
	void RequestShot(const VECTOR& vPos, const VECTOR& vSpeed, float angle,int shotKind);
	//地面との当たり判定
	void ReflectCollision(VECTOR vAddVec, int enemynum);
};
