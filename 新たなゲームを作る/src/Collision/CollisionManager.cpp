#include "CollisionManager.h"
#include "../system/Data.h"


//敵と玉の当たり判定
void CCollisionManager::CheckHitShotToEnemy(EnemyManager& cEnemyManager, ShotManager& cShotManager, CPlayer& cPlayer) {

	for (int i = 0; i < PL_SHOT_NUM; i++)
	{
		if (cShotManager.shotbase[i] != nullptr)
		{
			if (!cShotManager.shotbase[i]->GetIsActive()&& cShotManager.shotbase[i]->GetShotKind()!= 4)continue;
			for (int j = 0; j < ENEMY_NUM; j++)
			{
				if (cEnemyManager.enemybase[j] != nullptr)
				{
					//敵情報を取得し、生成されていなければ次へ
					//EnemyBase cEnemy = cEnemyManager.enemybase[j];
					if (!cEnemyManager.enemybase[j]->GetIs_Active()) continue;
					{
						if (HitcheckExec(cShotManager.shotbase[i]->GetPosition(),
							cEnemyManager.enemybase[j]->HitPosition(),
							cShotManager.shotbase[i]->GetNPCRadius(),
							cEnemyManager.enemybase[j]->GetRadius()) == true)
						{
							//ここまでくれば当たった
							cEnemyManager.enemybase[j]->BulletHitCalc(cShotManager.shotbase[i]->GetDamage());
							cShotManager.shotbase[i]->HitCalc();
							cPlayer.GetMoneyCalc(cEnemyManager.enemybase[j]->GetTake_Money());
						}
					}
				}
				else
				{
					break;
				}
			}
		}
	}
}
//敵とプレイヤーの当たり判定
void CCollisionManager::CheckHitPlayerToEnemy(EnemyManager& cEnemyManager, CPlayer& cPlayer)
{
	//プレイヤー情報を取得し、生成されていなければ次へ
	if (cPlayer.IsActive())
	{
		for (int j = 0; j < ENEMY_NUM; j++)
		{
			if (cEnemyManager.enemybase[j] != nullptr)
			{
				if (!cEnemyManager.enemybase[j]->GetIs_Active()) continue;
				{
					//座標と半径の取得
					if (HitcheckExec(cEnemyManager.enemybase[j]->HitPosition(), 
						cPlayer.GetPosition(),
						cEnemyManager.enemybase[j]->GetRadius(),
						cPlayer.GetRadius()) == true)
					{
						//ここまでくれば当たった
						cPlayer.HitCalc(cEnemyManager.enemybase[j]->HitPosition());
						cEnemyManager.enemybase[j]->PlayerHitCalc();
					}
				}
			}
			else
			{
				break;
			}
		}
	}
}
//敵と攻撃の当たり判定
void CCollisionManager::CheckHitAttackToEnemy(EnemyManager& cEnemyManager, AttackManager& cAttackmanager, CPlayer& cPlayer) {

		//玉情報を取得し、発射されていなければ次へ
		CAttack& cPlayerAttack = cAttackmanager.GetPlayerAttack();
		if (cPlayerAttack.IsActive())
		{
			for (int j = 0; j < ENEMY_NUM; j++)
			{
				if (cEnemyManager.enemybase[j] != nullptr)
				{
					if (!cEnemyManager.enemybase[j]->GetIs_Active()) continue;
					{
						//座標と半径の取得
						VECTOR vAttackPos;
						cPlayerAttack.GetPosition(vAttackPos);

						//座標と半径の取得
						if (HitcheckExec(vAttackPos,
							cEnemyManager.enemybase[j]->HitPosition(),
							cPlayerAttack.GetRadius(),
							cEnemyManager.enemybase[j]->GetRadius()) == true)
						{
							//ここまでくれば当たった
							cEnemyManager.enemybase[j]->AttackHitCalc(cPlayer, cAttackmanager.GetThrowAttack(), cAttackmanager.GetDamage());
							cPlayer.GetMoneyCalc(cEnemyManager.enemybase[j]->GetTake_Money());
							cPlayer.AttackHitcalc();
							cPlayerAttack.EnemyHitCalc();
						}
					}
				}
				else
				{
					break;
				}
			}
		}
}
//敵とトロッコの当たり判定
void CCollisionManager::CheckHitCartTOEnemy(EnemyManager& cEnemyManager, CCart& cCart){
	if (cCart.IsActive())
	{
		for (int j = 0; j < ENEMY_NUM; j++)
		{
			if (cEnemyManager.enemybase[j] != nullptr)
			{
				//敵情報を取得し、生成されていなければ次へ
				if (!cEnemyManager.enemybase[j]->GetIs_Active()) continue;
				{
					//座標と半径の取得
					if (HitcheckExec(cCart.GetPosition(),
						cEnemyManager.enemybase[j]->HitPosition(),
						cCart.GetRadius(),
						cEnemyManager.enemybase[j]->GetRadius()) == true)
					{
						//ここまでくれば当たった

						cCart.EnemyHitCalc(cEnemyManager.enemybase[j]->GetEnAngry(), cEnemyManager.enemybase[j]->GetATKCoolTime(), cEnemyManager.enemybase[j]->GetDamage());
						cEnemyManager.enemybase[j]->CartHitCalc();
					}
				}
			}
			else
			{
				break;
			}
		}
	}
}

//敵がトロッコに攻撃を仕掛ける距離の当たり判定
void CCollisionManager::CheckHitCartToSrth(EnemyManager& cEnemyManager, CCart& cCart) {
	if (cCart.IsActive())
		for (int j = 0; j < ENEMY_NUM; j++)
		{
			if (cEnemyManager.enemybase[j] != nullptr)
			{
				if (!cEnemyManager.enemybase[j]->GetIs_Active()) continue;
				{
					//座標と半径の取得
					if (HitcheckExec(cCart.GetPosition(),
						cEnemyManager.enemybase[j]->HitPosition(),
						cCart.GetRadius(),
						cEnemyManager.enemybase[j]->GetSearchRadius()) == true)
					{
						if (cEnemyManager.enemybase[j]->GetEnAngry() == false)
						{
							//ここまでくれば当たった
							cEnemyManager.enemybase[j]->SearchHitCalc();
						}

					}
				}
			}
			else
			{
				break;
			}
		}
}

//敵がプレイヤーに攻撃を仕掛ける距離の当たり判定
void CCollisionManager::CheckHitPlayerToSrth(EnemyManager& cEnemyManager, CPlayer& cPlayer)
{
	//プレイヤー情報を取得し、生成されていなければ次へ
	if (cPlayer.IsActive())
	{
		for (int j = 0; j < ENEMY_NUM; j++)
		{
			if (cEnemyManager.enemybase[j] != nullptr)
			{
				//敵情報を取得し、生成されていなければ次へ
				if (!cEnemyManager.enemybase[j]->GetIs_Active()) continue;
				{
					//座標と半径の取得
					if (HitcheckExec(cPlayer.GetPosition(),
						cEnemyManager.enemybase[j]->HitPosition(),
						cPlayer.GetRadius(),
						cEnemyManager.enemybase[j]->GetSearchRadius()) == true)
					{
						if (cEnemyManager.enemybase[j]->GetEnAngry())
						{
							//ここまでくれば当たった
							cEnemyManager.enemybase[j]->SearchHitCalc();
						}
					}
				}
			}
			else
			{
				break;
			}
		}
	}
}
//敵と防御判定の当たり判定
void CCollisionManager::CheckHitGuardToEnemy(EnemyManager& cEnemyManager, CPlayer& cPlayer)
{
	if (cPlayer.IsActive())
		if (cPlayer.IsGuardActive())
		for (int j = 0; j < ENEMY_NUM; j++)
		{
			if (cEnemyManager.enemybase[j] != nullptr)
			{
				if (!cEnemyManager.enemybase[j]->GetIs_Active()) continue;
				{
					//座標と半径の取得
					if (HitcheckExec(cPlayer.GetGuardPosition(),
						cEnemyManager.enemybase[j]->HitPosition(),
						cPlayer.GetGuradRadius(),
						cEnemyManager.enemybase[j]->GetRadius()) == true)
					{
						//ここまでくれば当たった
						cPlayer.GuardHitCalc();
						cEnemyManager.enemybase[j]->PlayerHitCalc();
					}
				}
			}
			else
			{
				break;
			}
		}
}
//プレイヤーと素材の当たり判定
void CCollisionManager::CheckHitPlayerToMaterial(MaterialManager& cMaterialManager, CPlayer& cPlayer)
{
	//プレイヤー情報を取得し、生成されていなければ次へ
	if (cPlayer.IsActive())
	{
		for (int j = 0; j < MATERIAL_NUM; j++)
		{
			if (cMaterialManager.materialbase[j] != nullptr)
			{
				if (!cMaterialManager.materialbase[j]->GetIsActive()) continue;
				{
					//座標と半径の取得
					if (HitcheckExec(cMaterialManager.materialbase[j]->GetPosition(),
						cPlayer.GetPosition(),
						cMaterialManager.materialbase[j]->GetRadius(),
						cPlayer.GetRadius()) == true)
					{
						if (cMaterialManager.materialbase[j]->GetBaunceFlag() ==false)
						{
							//ここまでくれば当たった
							cPlayer.MaterialHitCalc(cMaterialManager.materialbase[j]->GetMaterial_kind());
							cMaterialManager.materialbase[j]->PlayerHitCalc();
						}
					}
				}
			}
		}
	}
}
//プレイヤーとトロッコの当たり判定
void CCollisionManager::CheckHitPlayerToCart(CPlayer& cPlayer, CCart& cCart)
{
	if (cCart.IsActive() && cPlayer.IsActive())
	{
		//座標と半径の取得
		VECTOR vCartPos, vPlayerPos;
		float fCartRadius, fPlayerRadius;
		cCart.HitPosition(vCartPos);
		cPlayer.HitPosition(vPlayerPos);
		fCartRadius = cCart.GetRadius();
		fPlayerRadius = cPlayer.GetRadius();

		//敵のほうは当たり判定の中心を半分浮かせる
		vPlayerPos.y += fPlayerRadius;
		//玉と玉の当たり判定
		if (CHit::CheckSphereToSphere(vCartPos, vPlayerPos, fCartRadius, fPlayerRadius))
		{
			//ここまでくれば当たった
			cCart.PlayerHitCalc(cPlayer.GetMaterialHad_Num());
			cPlayer.CartHitCalc();
		}
	}
}
//投擲した素材とトロッコの当たり判定
void CCollisionManager::CheckHitShotToCart(CCart& cCart, ShotManager& cShotManager, CPlayer& cPlayer)
{
	for (int i = 0; i < PL_SHOT_NUM; i++)
	{
		if (cShotManager.shotbase[i] != nullptr)
		{
			if (!cShotManager.shotbase[i]->GetIsActive())continue;

			if (cCart.IsActive())
			{
				if (HitcheckExec(cShotManager.shotbase[i]->GetPosition(),
					cCart.GetPosition(),
					cShotManager.shotbase[i]->GetNPCRadius(),
					cCart.GetRadius()) == true)
				{
					//ここまでくれば当たった
					cShotManager.shotbase[i]->HitCalc();
					if (cShotManager.shotbase[i]->GetShotKind() == 4)
					{
						cCart.ShotHitCalc(cShotManager.shotbase[i]->GetDamage());
					}
					else
					{
						cCart.MaterialHitCalc();
					}
				}
			}
		}
	}
}
//プレイヤーの素材引き寄せ判定と素材の当たり判定
void CCollisionManager::CheckHitMagnetToMaterial(MaterialManager& cMaterialManager, CPlayer& cPlayer)
{
	//プレイヤー情報を取得し、生成されていなければ次へ
	if (cPlayer.IsActive())
	{
		for (int j = 0; j < MATERIAL_NUM; j++)
		{
			if (cMaterialManager.materialbase[j] != nullptr)
			{
				if (!cMaterialManager.materialbase[j]->GetIsActive()) continue;
				{
					//座標と半径の取得
					if (HitcheckExec(cMaterialManager.materialbase[j]->GetPosition(),
						cPlayer.GetPosition(),
						cMaterialManager.materialbase[j]->GetRadius(),
						cPlayer.GetMagnetRadius()) == true)
					{
						cMaterialManager.materialbase[j]->MagnetHitCalc(cPlayer.GetPosition());
					}
				}
			}
		}
	}
}
//プレイヤーと玉の当たり判定
void CCollisionManager::CheckHitShotToPlayer( ShotManager& cShotManager, CPlayer& cPlayer, COption& cOption) {

	for (int i = 0; i < PL_SHOT_NUM; i++)
	{
		if (cShotManager.shotbase[i] != nullptr)
		{
			if (!cShotManager.shotbase[i]->GetIsActive())continue;
			if (cPlayer.IsActive())
			{
				if (HitcheckExec(cShotManager.shotbase[i]->GetPosition(),
					cPlayer.GetPosition(),
					cShotManager.shotbase[i]->GetNPCRadius(),
					cPlayer.GetRadius()) == true)
				{
					//ここまでくれば当たった
					cShotManager.shotbase[i]->PlayerHitCalc();
					if (cShotManager.shotbase[i]->GetShotKind() == 4)
					{
						cPlayer.HitCalc(cShotManager.shotbase[i]->GetPosition());
					}
					else
					{
						cPlayer.ReUseMaterialHitCalc(cShotManager.shotbase[i]->GetHitField(),cShotManager.shotbase[i]->GetShotKind());
					}
				}
			}
		}
	}
}
//プレイヤーの防御と敵の投擲武器の当たり判定
void CCollisionManager::CheckHitShotToGuard(ShotManager& cShotManager, CPlayer& cPlayer)
{
	for (int i = 0; i < PL_SHOT_NUM; i++)
	{
		if (cShotManager.shotbase[i] != nullptr)
		{
			if (!cShotManager.shotbase[i]->GetIsActive())continue;
			if (cPlayer.IsActive() && cPlayer.IsGuardActive()&&cShotManager.shotbase[i]->GetShotKind() == 4)
			{
				if (HitcheckExec(cShotManager.shotbase[i]->GetPosition(),
					cPlayer.GetGuardPosition(),
					cShotManager.shotbase[i]->GetNPCRadius(),
					cPlayer.GetGuradRadius()) == true)
				{
					//ここまでくれば当たった
					cShotManager.shotbase[i]->HitCalc();
					cPlayer.GuardShotHitCalc();
				}
			}
		}
	}
}
//プレイヤーとプレイヤーの剣投げの当たり判定
void CCollisionManager::CheckHitPlayerToAttack(AttackManager& cAttackmanager, CPlayer& cPlayer)
{
		CAttack& cAttack = cAttackmanager.GetPlayerAttack();
		if (cAttack.IsThorwAttackActive())
		{
			//座標と半径の取得
			VECTOR vAttackPos, vPlayerPos;
			float FAttackRadius, fPlayerRadius;
			cAttack.GetPosition(vAttackPos);
			cPlayer.HitPosition(vPlayerPos);
			FAttackRadius = cAttack.GetRadius();
			fPlayerRadius = cPlayer.GetRadius();

			//敵のほうは当たり判定の中心を半分浮かせる
			vPlayerPos.y += FAttackRadius;
			//玉と玉の当たり判定
			if (CHit::CheckSphereToSphere(vAttackPos, vPlayerPos, FAttackRadius, fPlayerRadius))
			{
				//ここまでくれば当たった
				cPlayer.SwordHitCalc();
				cAttack.PlayerHitCalc();
			}
		}
}

//ギミックと素材の当たり判定
void CCollisionManager::CheckHitGimicToShot(CField& cField, ShotManager& cShotManager,CCart& cCart)
{
	for (int i = 0; i < PL_SHOT_NUM; i++)
	{
		if (cShotManager.shotbase[i] != nullptr)
		{
			if (!cShotManager.shotbase[i]->GetIsActive())continue;
			{
				if (cField.GetGimicActive()) continue;
				{
					if (HitcheckExec(cShotManager.shotbase[i]->GetPosition(),
						cField.GetTutorialTargetPos(),
						cShotManager.shotbase[i]->GetNPCRadius(),
						cField.Gettargetradius()) == true)
					{
						cShotManager.shotbase[i]->HitCalc();
						//ここまでくれば当たった
						cField.TargetHitCalc();
						cCart.TutorialTargetCalc();
					}
				}
			}
		}
	}
}
//ギミックとプレイヤーの攻撃の当たり判定
void CCollisionManager::CheckHitGimicToAttack(CField& cField,AttackManager& cAttackmanager)
{
	CData& data = CData::get_instance();
	CAttack& cAttack = cAttackmanager.GetPlayerAttack();
	if ( data.Getstagenumber() == 0)
	{
		if (cAttack.IsActive())
		{
			//座標と半径の取得
			VECTOR vAttackPos, vGimicPos;
			float FAttackRadius, fGimicRadius;
			cAttack.GetPosition(vAttackPos);
			cField.HitleverPosition(vGimicPos);
			FAttackRadius = cAttack.GetRadius();
			fGimicRadius = cField.GetRadius2();

			vGimicPos.y += FAttackRadius;
			//玉と玉の当たり判定
			if (CHit::CheckSphereToSphere(vAttackPos, vGimicPos, FAttackRadius, fGimicRadius))
			{
				cField.MaterialHitCalc();
			}
		}
	}
	if (cAttack.IsActive())
	{
		//座標と半径の取得
		VECTOR vAttackPos, vGimicPos;
		float FAttackRadius, fGimicRadius;
		cAttack.GetPosition(vAttackPos);
		cField.HitPosition2(vGimicPos);
		FAttackRadius = cAttack.GetRadius();
		fGimicRadius = cField.GetRadius2();

		vGimicPos.y += FAttackRadius;
		//玉と玉の当たり判定
		if (CHit::CheckSphereToSphere(vAttackPos, vGimicPos, FAttackRadius, fGimicRadius))
		{
			cField.AttackHitCalc();
		}
	}
	if (cAttack.IsActive())
	{
		//座標と半径の取得
		VECTOR vAttackPos, vGimicPos;
		float FAttackRadius, fGimicRadius;
		cAttack.GetPosition(vAttackPos);
		cField.HitStringPosition1(vGimicPos);
		FAttackRadius = cAttack.GetRadius();
		fGimicRadius = cField.GetRadius2();

		vGimicPos.y -= FAttackRadius+12.0f;
		//玉と玉の当たり判定
		if (CHit::CheckSphereToSphere(vAttackPos, vGimicPos, FAttackRadius, fGimicRadius))
		{
			cField.Gimic2_String1_HitCalc();
		}
	}
	if (cAttack.IsActive())
	{
		//座標と半径の取得
		VECTOR vAttackPos, vGimicPos;
		float FAttackRadius, fGimicRadius;
		cAttack.GetPosition(vAttackPos);
		cField.HitStringPosition2(vGimicPos);
		FAttackRadius = cAttack.GetRadius();
		fGimicRadius = cField.GetRadius2();

		vGimicPos.y -= FAttackRadius + 12.0f;
		//玉と玉の当たり判定
		if (CHit::CheckSphereToSphere(vAttackPos, vGimicPos, FAttackRadius, fGimicRadius))
		{
			cField.Gimic2_String2_HitCalc();
		}
	}
}

//プレイヤーとギミックシステム関係の当たり判定
void CCollisionManager::CheckHitWatchGimicToPlayer(CField& cField, CPlayer& cPlayer, CUI& cUI, EnemyManager& cEnemyManager, CCart& cCart,int stagenumber)
{		
	if (!cField.GetGimicActive())
	{

		//座標と半径の取得
		VECTOR vPlayerPos, vFieldPos;
		float fPlayerRadius, fFieldRadius;
		cPlayer.HitPosition(vPlayerPos);
		cField.HitPosition(vFieldPos);
		fPlayerRadius = cPlayer.GetRadius();
		fFieldRadius = cField.Getm_fDrawRadius();

		//敵のほうは当たり判定の中心を半分浮かせる
		vFieldPos.y += fPlayerRadius;
		//玉と玉の当たり判定
		if (CHit::CheckSphereToSphere(vPlayerPos, vFieldPos, fPlayerRadius, fFieldRadius))
		{
			cField.GimicHitCalc();
		}
		else
		{
			cField.NotGimicHitCalc();
		}
	}
	for (int index = 0; cField.GetTUTORIAL_NUM() > index; index++)
	{
		if (stagenumber == 5)
		{
			//座標と半径の取得
			VECTOR vPlayerPos, vFieldPos;
			float fPlayerRadius, fFieldRadius;
			cPlayer.HitPosition(vPlayerPos);
			cField.HitTextPosition(vFieldPos, index);
			fPlayerRadius = cPlayer.GetRadius();
			fFieldRadius = cField.GetTEXT_Radius();

			//敵のほうは当たり判定の中心を半分浮かせる
			vFieldPos.y += fPlayerRadius;
			//玉と玉の当たり判定
			if (CHit::CheckSphereToSphere(vPlayerPos, vFieldPos, fPlayerRadius, fFieldRadius))
			{
				cField.Tutorial_HitCalc(index);
			}
			else
			{
				cField.Tutorial_NotHitCalc(index);
			}
		}
	}
	for (int index = 0; cField.GetTUTORIAL_NUM() > index; index++)
	{
		if (stagenumber == 5)
		{
			int enemykillnum = 0;
			//座標と半径の取得
			VECTOR vPlayerPos, vFieldPos;
			float fPlayerRadius, fFieldRadius;
			cPlayer.HitPosition(vPlayerPos);
			cField.HitTutorialPosition(vFieldPos, index);
			fPlayerRadius = cPlayer.GetRadius();
			fFieldRadius = cField.GetPoint_Radius();

			vFieldPos.y += fPlayerRadius;
			if (CHit::CheckSphereToSphere(vPlayerPos, vFieldPos, fPlayerRadius, fFieldRadius))
			{
				
				for (int index = 0; index < ENEMY_NUM; index++)
				{
					if (cEnemyManager.enemybase[index] != nullptr)
					{
						enemykillnum += cEnemyManager.enemybase[index]->GetDeadNum();
					}
				}
				cUI.TextFlugCalc(index, enemykillnum, cCart.GetHealth());
				cField.TutorialPointHitcalc(index, enemykillnum, cPlayer.IsGetShotModeActive(),cCart.GetHealth());
			}
		}
	}
	if (stagenumber == 2)
	{
		//座標と半径の取得
		VECTOR vPlayerPos, vFieldPos;
		float fPlayerRadius, fFieldRadius;
		cPlayer.HitPosition(vPlayerPos);
		cField.HitP_ButtonPosition2(vFieldPos);
		fPlayerRadius = cPlayer.GetRadius();
		fFieldRadius = cField.GetRadius2();

		//敵のほうは当たり判定の中心を半分浮かせる
		vFieldPos.y += fPlayerRadius;
		//玉と玉の当たり判定
		if (CHit::CheckSphereToSphere(vPlayerPos, vFieldPos, fPlayerRadius, fFieldRadius))
		{
			cField.P_Button_PushCalc();
		}
		else
		{
			cField.P_Button_NotPushCalc();
		}
	}
}

//敵がトロッコを見つける判定
void CCollisionManager::CheckHitDiscoveredEnemytoCart(EnemyManager& cEnemyManager, CCart& cCart) {
	if (cCart.IsActive())
		for (int j = 0; j < ENEMY_NUM; j++)
		{
			if (cEnemyManager.enemybase[j] != nullptr)
			{
				if (!cEnemyManager.enemybase[j]->GetIs_Active()) continue;
				{
					//玉と玉の当たり判定
					if (HitcheckExec(cCart.GetPosition(),
						cEnemyManager.enemybase[j]->HitPosition(),
						cCart.GetSearchRadius(),
						cEnemyManager.enemybase[j]->GetRadius()) == true)
					{
						if (cEnemyManager.enemybase[j]->GetEnAngry() == false)
						{
							//ここまでくれば当たった
							cEnemyManager.enemybase[j]->DiscoveredExec();
						}
					}
				}
			}
			else
			{
				break;
			}
		}
}
//敵がプレイヤーを見つける判定
void  CCollisionManager::CheckHitDiscoveredEnemytoPlayer(EnemyManager& cEnemyManager, CPlayer& cPlayer)
{
	//プレイヤー情報を取得し、生成されていなければ次へ
	if (cPlayer.IsActive())
	{
		for (int j = 0; j < ENEMY_NUM; j++)
		{
			if (cEnemyManager.enemybase[j] != nullptr)
			{
				//敵情報を取得し、生成されていなければ次へ
				if (!cEnemyManager.enemybase[j]->GetIs_Active()) continue;
				{
					if (HitcheckExec(cPlayer.GetPosition(),
						cEnemyManager.enemybase[j]->HitPosition(),
						cPlayer.GetSearchRadius(),
						cEnemyManager.enemybase[j]->GetRadius()) == true)
					{
						cEnemyManager.enemybase[j]->PlayerDiscoveredExec();
					}
				}
			}
			else
			{
				break;
			}
		}
	}
}


bool CCollisionManager::HitcheckExec(VECTOR Pos1, VECTOR Pos2, float Radius1, float Radius2)
{
	//敵のほうは当たり判定の中心を半分浮かせる
	Pos1.y += 10.0f;
	Pos2.y += 10.0f;
	//玉と玉の当たり判定
	if (CHit::CheckSphereToSphere(Pos1, Pos2, Radius1, Radius2))
	{
		return true;
	}
	else
	{
		return false;
	}
}