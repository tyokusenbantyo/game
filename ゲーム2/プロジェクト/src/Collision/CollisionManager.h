#pragma once

#include "../enemy/enemymanager.h"
#include "../shot/shotmanager.h"
#include "../Hit/Hit.h"
#include "../Player/Player.h"
#include "../Attack/Attackmanager.h"
#include "../Cart/Cart.h"
#include "../guard/guard.h"
#include "../material/MaterialManager.h"
#include "../field/field.h"
#include "../system/option.h"
#include "../system/UI.h"

class CCollisionManager
{
public:
	//敵と素材投擲の当たり判定
	static void CheckHitShotToEnemy(EnemyManager& cEnemyManager, ShotManager& cShotManager,CPlayer& cPlayer);
	//敵とプレイヤーの当たり判定
	static void CheckHitPlayerToEnemy(EnemyManager& cEnemyManager, CPlayer& cPlayer);
	//敵の攻撃の当たり判定
	static void CheckHitAttackToEnemy(EnemyManager& cEnemyManager, AttackManager& cAttackmanager, CPlayer& cPlayer);
	//敵とトロッコの当たり判定
	static void CheckHitCartTOEnemy(EnemyManager& cEnemyManager,CCart& cCart);
	//敵がトロッコに攻撃を仕掛ける距離の当たり判定
	static void CheckHitCartToSrth(EnemyManager& cEnemyManager, CCart& cCart);
	//敵がプレイヤーに攻撃を仕掛ける距離の当たり判定
	static void CheckHitPlayerToSrth(EnemyManager& cEnemyManager, CPlayer& cPlayer);
	//敵と防御判定の当たり判定
	static void CheckHitGuardToEnemy(EnemyManager& cEnemyManager, CPlayer& cPlayer);
	//プレイヤーと素材の当たり判定
	static void CheckHitPlayerToMaterial(MaterialManager& cMaterialManager, CPlayer& cPlayer);
	//トロッコとプレイヤーの当たり判定
	static void CheckHitPlayerToCart(CPlayer& cPlayer, CCart& cCart);
	//トロッコの素材投擲の当たり判定
	static void CheckHitShotToCart(CCart& cCart, ShotManager& cShotManager, CPlayer& cPlayer);
	//プレイヤーの素材引き寄せ判定と素材の当たり判定
	static void CheckHitMagnetToMaterial(MaterialManager& cMaterialManager, CPlayer& cPlayer);
	//プレイヤーと敵の投擲武器の当たり判定
	static void CheckHitShotToPlayer(ShotManager& cShotManager, CPlayer& cPlayer,COption& cOption);
	//プレイヤーの防御と敵の投擲武器の当たり判定
	static void CheckHitShotToGuard(ShotManager& cShotManager, CPlayer& cPlayer);
	//プレイヤーとプレイヤーの剣投げの当たり判定
	static void CheckHitPlayerToAttack(AttackManager& cAttackmanager, CPlayer& cPlayer);
	//素材とギミックの当たり判定
	static void CheckHitGimicToShot(CField& cField, ShotManager& cShotManager, CCart& cCart);
	//攻撃とギミックの当たり判定
	static void CheckHitGimicToAttack(CField& cField, AttackManager& cAttackmanager);
	//プレイヤーとギミックシステム関係の当たり判定
	static void CheckHitWatchGimicToPlayer(CField& cField, CPlayer& cPlayer,CUI& cUI, EnemyManager& enemymanger,CCart& cCart, int stagenumber);
	//敵がトロッコを見つける判定
	static void CheckHitDiscoveredEnemytoCart(EnemyManager& enemymanger,CCart& cCart);
	//敵がプレイヤーを見つける判定
	static void CheckHitDiscoveredEnemytoPlayer(EnemyManager& enemymanger, CPlayer& cplayer);


	static bool HitcheckExec( VECTOR Pos1, VECTOR Pos2,float Radius1,float Radius2);
};