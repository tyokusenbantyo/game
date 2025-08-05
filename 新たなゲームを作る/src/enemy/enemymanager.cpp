#include "enemymanager.h"
#include <fstream>
#include "../system/Data.h"
#include "../Input/Input.h"

//定義関連

int WAIT_TIME = 60;


//コンストラクタ
EnemyManager::EnemyManager()
{
	m_iWaitCnt = 0;
	for (int i = 0; i < 3; i++)
	{
		iHndl[i] = { 0 };
	}
	m_fRadius[0] = ENEMYRADIUS1;
	m_fRadius[1] = ENEMYRADIUS2;
	m_fRadius[2] = ENEMYRADIUS3;
	m_fRadius[3] = ENEMYRADIUS4;

	memset(&vPos, 0, sizeof(VECTOR));
	movepoint[0] = { -570,0,0 };
	movepoint[1] = { -710,0,-200 };
	movepoint[2] = { -710,0,-500 };
	movepoint[3] = { -950,0,-500 };
	movepoint[4] = { -950,0,-100 };
	movepoint[5] = { -950,162, 140 };
	weapon_hndl = -1;
	walkpoint = -1;
	Randpoint = -1;

}


//デストラクタ
EnemyManager::~EnemyManager()
{
	for (int i = 0; i < ENEMY_NUM; i++)
	{
		if (enemybase[ENEMY_NUM] != nullptr)
		{
			enemybase[i]->~EnemyBase();
		}
	}
}

//初期化
void EnemyManager::Init()
{
	CData& data = CData::get_instance();
	spawnflag = true;

	befStagenumber = -1;
	prevstagenumber = -1;
	SetSpawn(data.Getstagenumber());
}


//ロード
void EnemyManager::Load()
{
	iHndl[0] = MV1LoadModel(ENEMY_MODEL_PATH1);
	MV1SetScale(iHndl[0], VGet(0.075f, 0.075f, 0.075f));
	iHndl[1] = MV1LoadModel(ENEMY_MODEL_PATH2);
	iHndl[2] = MV1LoadModel(ENEMY_MODEL_PATH3);
	iHndl[3] = MV1LoadModel(ENEMY_MODEL_PATH4);

	for (int i = 0; i < ENEMY_NUM; i++)
	{
		if (enemybase[i] != nullptr)
		{
			enemybase[i]->Load(iHndl[enemybase[i]->GetEnemy_kinds()]);
		}
	}
}

//終了処理
void EnemyManager::Exit()
{
	for (int i = 0; i < ENEMY_NUM; i++)
	{
		if (enemybase[i] != nullptr)
		{
			enemybase[i]->Exit();
			delete enemybase[i];
			enemybase[i] = nullptr;
		}
	}
	for (int i = 0; i < 4; i++)
	{
		MV1DeleteModel(iHndl[i]);
	}
	spawnflag = true;
	befStagenumber = -1;
}

//毎フレーム呼ぶ処理
void EnemyManager::Step(float Damage,
	bool Attackmoving, 
	VECTOR PlayerPos,
	CCart& cCart,
	bool PlayerActive,
	CField& cField,
	ShotManager& cShotManager,
	VECTOR CartPos,
	bool ThrowAttackflag,
	int MoveP
)
{
	CData& data = CData::get_instance();
	ResetSpawn();
	for (int index = 0; index < ENEMY_NUM; index++)
	{
		if (enemybase[index] != nullptr)
		{
			if (enemybase[index]->GetIs_Active())
			{
				ReflectCollision(cField.HitCheck(enemybase[index]->HitPosition(), enemybase[index]->GetRadius()), index);
			}
			enemybase[index]->SetPlayerPos(PlayerPos);
			enemybase[index]->SetCartPos(CartPos);
			enemybase[index]->SetPlayerIsActive(PlayerActive);

			enemybase[index]->SetThrowAttackFlug(ThrowAttackflag);
			enemybase[index]->SetAttackmoving(Attackmoving);
			enemybase[index]->SetHitField(cField.GetHitFlag());


			enemybase[index]->Step();

			if (enemybase[index]->GetIs_Active())
			{
				iEnemyCnt++;
			}


		}


		if (index == ENEMY_NUM - 1)
		{
			m_iWaitCnt++;
			RequestEnemy(cCart, data.Getstagenumber());
		}
	}
}

//更新処理
void EnemyManager::Draw()
{
	for (int i = 0; i < ENEMY_NUM; i++)
	{
		if (enemybase[i] != nullptr)
		{
			if (!enemybase[i]->GetIs_Active())continue;
			enemybase[i]->Draw();
		}
	}
}

//敵リクエスト
void EnemyManager::RequestEnemy(CCart& cCart, int stagenumber)
{
	bool reqestflag = false;
	//ステージのpos情報を全て受け取り、最後の情報が終わるまで回す

	if (spawnflag)
	{
		switch (stagenumber)
		{
		case 0:
			for (int index = 0; index < cCart.GetMaxMovePos(); index++)
			{
				SpawnEnemy(cCart.Getmovepoint(index), MaxSpawnCount, false);
			}
			break;
		case 1:
			spawnflag = false;
			break;
		case 2:
			//現状の処理だと違う敵に、下記の情報が入り、同じ体力になってしまう
			for (int index = 0; index < cCart.GetMaxMovePos(); index++)
			{
				SpawnEnemy(cCart.Getmovepoint(index), MaxSpawnCount2, false);
			}
			break;
		case 3:
			break;
		case 4:
			break;
		case 5:
				SpawnEnemy(Tutorial_Spawn_Pos, MaxSpawnCount,true);
			break;
		default:
			break;
		}
	}
}

void EnemyManager::SpawnEnemy(VECTOR pos,int Spawnpoint, bool tutorialflag)
{
	int spawncount = 0;
	//敵が生成されるとspawncountが+1されMaxSpawnCount（最大数）と同等の数もしくはそれ以上スポーンさせると生成を止める
	for (int i = 0; i < ENEMY_NUM; i++)
	{
		if (enemybase[i] != nullptr)
		{
			int range = GetRand(70);
			int a = GetRand(628);
			float rad = (float)a;
			rad /= 100;
			vPos.x = pos.x + range * (float)sin(rad);
			vPos.y = pos.y;
			vPos.z = pos.z + range * (float)cos(rad);
			if (Spawnpoint > spawncount)
			{
				if (enemybase[i]->RequestEnemy(vPos, tutorialflag))
				{
					spawncount++;
				}
			}
			else
			{
				spawnflag = false;
				break;
			}
		}
		else
		{
			spawnflag = false;
			break;
		}
	}
	
}

void EnemyManager::ReflectCollision(VECTOR vAddVec,	int enemynum)
{
	enemybase[enemynum]->ReflectCollision(vAddVec);
}

void EnemyManager::SetSpawn(int stagenumber)
{
	CData& data = CData::get_instance();
	int cnt = 0;

	for (int i = 0; i < ENEMY_NUM; i++)
	{
		delete enemybase[i];
		enemybase[i] = nullptr;
	}
	m_iWaitCnt = (float)WAIT_TIME;
	switch (stagenumber)
	{
	case 0:
		SpawnTable(MaxSpawnCount, 6, StageSpawn_probabiloty[0][0], StageSpawn_probabiloty[0][1], StageSpawn_probabiloty[0][2], StageSpawn_probabiloty[0][3]);
		break;
	case 1:
		break;
	case 2:
		SpawnTable(MaxSpawnCount2, 6, StageSpawn_probabiloty[1][0], StageSpawn_probabiloty[1][1], StageSpawn_probabiloty[1][2], StageSpawn_probabiloty[1][3]);
		break;
	case 5:
		SpawnTable(MaxSpawnCount, 1, Tutorial_Spawn_robabiloty[0], Tutorial_Spawn_robabiloty[1], Tutorial_Spawn_robabiloty[2], Tutorial_Spawn_robabiloty[3]);
		break;
	default:
		SpawnTable(MaxSpawnCount, 6, StageSpawn_probabiloty[0][0], StageSpawn_probabiloty[0][1], StageSpawn_probabiloty[0][2], StageSpawn_probabiloty[0][3]);
		break;
	}

}

void EnemyManager::SpawnTable(int SpawnCount,
	int movepointNum,
	int Enemy1_spawn_probabiloty,
	int Enemy2_spawn_probabiloty,
	int Enemy3_spawn_probabiloty,
	int Enemy4_spawn_probabiloty)
{
	for (int i = 0; i < SpawnCount * movepointNum; i++)
	{
		Randpoint = GetRand(100);
		if (Randpoint >= 0 && Randpoint <= Enemy1_spawn_probabiloty)
		{
			enemybase[i] = new CEnemy;
		}
		if (Randpoint >= Enemy1_spawn_probabiloty+1 && Randpoint <= Enemy1_spawn_probabiloty+ Enemy2_spawn_probabiloty)
		{
			enemybase[i] = new CEnemy2;
		}
		if (Randpoint >= Enemy1_spawn_probabiloty + Enemy2_spawn_probabiloty+1 && Randpoint <= Enemy1_spawn_probabiloty + Enemy2_spawn_probabiloty+ Enemy3_spawn_probabiloty)
		{
			enemybase[i] = new CEnemy3;
		}
		if (Randpoint >= Enemy1_spawn_probabiloty + Enemy2_spawn_probabiloty + Enemy3_spawn_probabiloty+1 && Randpoint <= Enemy1_spawn_probabiloty + Enemy2_spawn_probabiloty + Enemy3_spawn_probabiloty+ Enemy4_spawn_probabiloty)
		{
			enemybase[i] = new CEnemy4;
		}
		enemybase[i]->Init();
	}
}

void EnemyManager::ResetSpawn()
{
	CData& data = CData::get_instance();
	if ((prevstagenumber != data.Getstagenumber()) && spawnflag == false)
	{
		SetSpawn(data.Getstagenumber());
		Load();
		spawnflag = true;
	}
	prevstagenumber = data.Getstagenumber();
}