#include "shotmanager.h"

//コンストラクタ
ShotManager::ShotManager()
{

}


//デストラクタ
ShotManager::~ShotManager()
{

}

//初期化
void ShotManager::Init()
{

}


//ロード
void ShotManager::Load()
{
	ShotModel[0] = MV1LoadModel(PLSHOT_MODEL_PATH);
	ShotModel[1] = MV1LoadModel(PLSHOT_MODEL_PATH2);
	ShotModel[2] = MV1LoadModel(PLSHOT_MODEL_PATH3);
	ShotModel[3] = MV1LoadModel(PLSHOT_MODEL_PATH4);
	ShotModel[4] = MV1LoadModel(ENEMY_SHOT_MODEL_PATH);
}

//終了処理
void ShotManager::Exit()
{
	for (int i = 0; i < PL_SHOT_NUM; i++)
	{
		if (shotbase[i] != nullptr)
		{
			shotbase[i]->Exit();
		}
	}
}

//毎フレーム呼ぶ処理
void ShotManager::Step(CField& cField)
{
	for (int index = 0; index < PL_SHOT_NUM; index++)
	{
		if (shotbase[index] != nullptr)
		{
			if (shotbase[index]->GetIsActive() == true)
			{
				ReflectCollision(cField.HitCheck(shotbase[index]->GetPosition(), shotbase[index]->GetGroundRadius()), index);
				shotbase[index]->SetHitField(cField.GetHitFlag());
			}
			shotbase[index]->Step();
			if (shotbase[index]->GetIsActive() == false)
			{
				shotbase[index] = nullptr;
			}
		}
	}
}

//更新処理
void ShotManager::Draw(int materialmode)
{
	for (int i = 0; i < PL_SHOT_NUM; i++)
	{
		if (shotbase[i] != nullptr)
		{
			shotbase[i]->Draw();
		}
	}
}

//プレイヤーのショットリクエスト
void ShotManager::RequestShot(const VECTOR& vPos, const VECTOR& vSpeed,float angle, int shotKind)
{
	for (int i = 0; i < PL_SHOT_NUM; i++)
	{
		if (shotbase[i] == nullptr)
		{
			switch (shotKind)
			{
			case 0:
				shotbase[i] = new CShot;
				break;
			case 1:
				shotbase[i] = new CShot2;
				break;
			case 2:
				shotbase[i] = new CShot3;
				break;
			case 3:
				shotbase[i] = new CShot4;
				break;
			case 4:
				shotbase[i] = new CEnemyShot;
				break;
			default:
				break;
			}
			shotbase[i]->Init();
			shotbase[i]->Load(ShotModel[shotKind]);
			break;
		}
	}
	for (int i = 0; i < PL_SHOT_NUM; i++)
	{
		if (shotbase[i] != nullptr)
		{
			if(shotKind== shotbase[i]->GetShotKind())
			if (shotbase[i]->RequestShot(vPos, vSpeed, angle))
			{
				break;
			}
		}
		else
		{
			break;
		}
	}
}
void ShotManager::ReflectCollision(VECTOR vAddVec, int enemynum)
{
	shotbase[enemynum]->ReflectCollision(vAddVec);
}
