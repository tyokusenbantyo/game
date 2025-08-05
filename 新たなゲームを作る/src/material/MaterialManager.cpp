#include "MaterialManager.h"

//定義関連

static const int WAIT_TIME = 15;

//コンストラクタ
MaterialManager::MaterialManager()
{
}


//デストラクタ
MaterialManager::~MaterialManager()
{
	for (int i = 0; i < MATERIAL_NUM; i++)
	{
		if (materialbase[i] != nullptr)
		{
			materialbase[i]->Exit();
		}
		else
		{
			break;
		}
	}
}

//初期化
void MaterialManager::Init()
{
}


//ロード
void MaterialManager::Load()
{
	Model[0] = MV1LoadModel(MATERIAL_MODEL_PATH);
	Model[1] = MV1LoadModel(MATERIAL2_MODEL_PATH);
	Model[2] = MV1LoadModel(MATERIAL3_MODEL_PATH);
	Model[3] = MV1LoadModel(MATERIAL4_MODEL_PATH);
}

//終了処理
void MaterialManager::Exit()
{
	for (int i = 0; i < MATERIAL_NUM; i++)
	{
		if (materialbase[i] != nullptr)
		{
			materialbase[i]->Exit();
			delete materialbase[i];
			materialbase[i] = nullptr;
		}
	}
}

//毎フレーム呼ぶ処理
void MaterialManager::Step(EnemyManager& enemymanager, CField& cField)
{
	for (int index = 0; index < MATERIAL_NUM; index++)
	{
		if (index == 0)
		{
			int iMaterialCnt = 0;
		}

		if (materialbase[index] != nullptr)
		{
			if (materialbase[index]->GetIsActive() == true)
			{
				ReflectCollision(cField.HitCheck(materialbase[index]->GetPosition(), materialbase[index]->GetRadius()), index);
				materialbase[index]->SetHitField(cField.GetHitFlag());
			}
			materialbase[index]->SetMaterialLevel();
			materialbase[index]->Step();

			if (materialbase[index]->GetIsActive())
				iMaterialCnt++;
			if (materialbase[index]->GetIsActive() == false)
			{
				materialbase[index] = nullptr;
			}
		}
		if (index < ENEMY_NUM)
		{
			if (enemymanager.enemybase[index] != nullptr)
			{
				//マテリアル情報を取得し、生成されていなければ次へ
				if (enemymanager.enemybase[index]->GetDeadFlug())
				{
					RequestMaterial(enemymanager.enemybase[index]->GetDeadPos(), enemymanager.enemybase[index]->GetEnemy_kinds());
				}
			}
		}
	}
}

//更新処理
void MaterialManager::Draw()
{
	for (int i = 0; i < MATERIAL_NUM; i++)
	{
		if (materialbase[i] != nullptr)
		{
			materialbase[i]->Draw();
		}
	}
}

//素材リクエスト
void MaterialManager::RequestMaterial(VECTOR Enemy_pos, int EnemyKind)
{
	VECTOR vPos = Enemy_pos;
	VECTOR vSpeed[1];
	vSpeed[0] = VGet(0.5f, 0.5f, 0.5f);
	for (int i = 0; i < MATERIAL_NUM; i++)
	{
		if (materialbase[i] == nullptr)
		{
			switch (EnemyKind)
			{
			case 0:
				materialbase[i] = new CMaterial_slime;
				break;
			case 1:
				materialbase[i] = new CMaterial_goblin;
				break;
			case 2:
				materialbase[i] = new CMaterial_skull;
				break;
			case 3:
				materialbase[i] = new CMaterial_robo;
				break;
			default:
				break;
			}
			materialbase[i]->Init();
			materialbase[i]->Load(Model[EnemyKind]);
			break;
		}
	}
	for (int i = 0; i < MATERIAL_NUM; i++)
	{
		if (materialbase[i] != nullptr)
		{
			if (EnemyKind == materialbase[i]->GetMaterial_kind())
			{
				if (materialbase[i]->RequestMaterial(vPos, vSpeed[0]))
				{
					break;
				}
			}
		}
	}
}
void MaterialManager::ReflectCollision(VECTOR vAddVec, int enemynum)
{
	materialbase[enemynum]->ReflectCollision(vAddVec);
}
