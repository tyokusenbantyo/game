#pragma once
#include "enemy_slime.h"
#include "enemy_goblin.h"
#include "enemy_skull.h"
#include "enemy_robo.h"
#include "DxLib.h"
#include "../shot/shotmanager.h"
#include "../Cart/Cart.h"
#include "../field/field.h"

#define ENEMY_NUM (60)

constexpr char ENEMY_MODEL_PATH1[] = { "model/enemy/mob1.mv1" };

constexpr char ENEMY_MODEL_PATH2[] = { "model/enemy/mob2.mv1" };

constexpr char ENEMY_MODEL_PATH3[] = { "model/enemy/mob3.mv1" };

constexpr char ENEMY_MODEL_PATH4[] = { "model/enemy/mob4.mv1" };

class EnemyManager
{
private:
	//スポーンする際以下の値を参照し、MaxSpawnCount×敵スポーン地点数分、敵を生成する
	const int MaxSpawnCount = 3;
	const int MaxSpawnCount2 = 8;
	//ステージごとのスポーン確率
	const int StageSpawn_probabiloty[4][4] = { 100,0,0,0 ,70,30,0,0 ,100,0,0,0, 100,0,0,0 };
	const VECTOR Tutorial_Spawn_Pos = { -1298.0,69.0,2.5 };
	//チュートリアルのスポーン確率
	const int Tutorial_Spawn_robabiloty[4] = { 100,0,0,0 };
	VECTOR spawnpos[ENEMY_NUM];

	VECTOR vPos;
	int iHndl[4];
	int weapon_hndl;
	float m_iWaitCnt;	//敵が生成されるまでの時間
	float gravity = 0.0f;
	float m_fRadius[4];			//敵の半径
	float iEnemyCnt = 0.0f;
	VECTOR movepoint[6];		//トロッコが通る道の指標となるもの
	int walkpoint;
	int Randpoint;
	int befStagenumber;			//1フレーム前のステージ
	bool spawnflag;				//敵の生成を始めるフラグ
	int prevstagenumber;
public:
	EnemyBase* enemybase[ENEMY_NUM + 1];

	//コンストラクタ・デストラクタ
	EnemyManager();
	~EnemyManager();

	//初期化
	void Init();
	//データロード
	void Load();
	//終了処理
	void Exit();
	//繰り返し行う処理
	void Step(float Damage,
		bool Attackmoving,
		VECTOR PlayerPos,
		CCart& cCart,
		bool PlayerActive,
		CField& cField,
		ShotManager& cShotManager,
		VECTOR CartPos,
		bool ThrowAttackflag,
		int MoveP
		);
	//描画処理
	void Draw();

	void ResetSpawn();

	void SpawnEnemy(VECTOR pos,int MaxSpawnPos,bool tutorialflag);
	//敵の生成確率処理
	// （敵の1から4までの生成確率の合計が１００を超えた場合、敵4から生成率を勝手に減少させます。）
	// 生成確率の合計が１００に満たない場合、プログラムが停止する場合があります。
	//例：SpawnTable(MaxSpawnCount,6,60,20,15,15)→実行中の生成率（敵１:６０%、敵２:２０%、敵３:１５%、敵４:５%）
	void SpawnTable(int SpawnCount,//一地点での生成数
		int movepointNum,//生成地点の最大数
		int Enemy1_spawn_probabiloty,//敵１の生成確率
		int Enemy2_spawn_probabiloty, //敵２の生成確率
		int Enemy3_spawn_probabiloty, //敵３の生成確率
		int Enemy4_spawn_probabiloty);//敵４の生成確率

	//敵情報取得
	void ReflectCollision(VECTOR vAddVec,int enemynum);

	int GetHndl() { return iHndl[0]; }

	void SetSpawn(int stagenumber);
private:
	//敵リクエスト
	void RequestEnemy(CCart& cCart, int stagenumber);
};