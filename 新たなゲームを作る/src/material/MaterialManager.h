#pragma once
#include "Material_slime.h"
#include "Material_goblin.h"
#include "Material_skull.h"
#include "Material_robo.h"
#include "../enemy/enemymanager.h"
#include "../field/field.h"

#define MATERIAL_NUM (80)

constexpr char MATERIAL_MODEL_PATH[] =
{ "model/material/material.mv1" };

static const char MATERIAL2_MODEL_PATH[] =
{ "model/material/material2.mv1" };

static const char MATERIAL3_MODEL_PATH[] =
{ "model/material/material3.mv1" };

static const char MATERIAL4_MODEL_PATH[] =
{ "model/material/material4.mv1" };

class MaterialManager
{
private:
	int iMaterialCnt = 0;
	int m_iWaitCnt;	//素材が生成されるまでの時間
	int Model[4];
public:
	CMaterialBase* materialbase[MATERIAL_NUM + 1];
	//コンストラクタ・デストラクタ
	MaterialManager();
	~MaterialManager();

	//初期化
	void Init();
	//データロード
	void Load();
	//終了処理
	void Exit();
	//繰り返し行う処理
	void Step(EnemyManager &enemymanager,CField& cField);
	//描画処理
	void Draw();
	
	void ReflectCollision(VECTOR vAddVec, int enemynum);
private:
	//素材リクエスト
	void RequestMaterial(VECTOR Enemy_pos,int EnemyKind);
};