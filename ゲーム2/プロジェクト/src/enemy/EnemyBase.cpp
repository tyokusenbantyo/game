#include "EnemyBase.h"
#include "../system/Data.h"

//コンストラクタ
EnemyBase::EnemyBase()
{
	memset(&m_vPlayer_Pos, 0, sizeof(VECTOR));
	memset(&m_vCart_Pos, 0, sizeof(VECTOR));
	memset(&SpawnPos, 0, sizeof(VECTOR));
	memset(&Angle, 0, sizeof(VECTOR));

	m_vPlayerActive = false;
	m_vThrowAttackFlug = false;
	m_vAttackMovingflag = false;

	m_isActive = false;
	GetHitfield = false;
	attackflag = false;
	enemy_angry = false;
	Discovered_flag = false;
	moveflag = false;
	moverag = 0;

	Mintake_money = 0;
	takeRandomMoney = 0;
	knockback_flag = false;
	m_vHealth = 0;
	Deadnum = 0;
}

void EnemyBase::Damage(float damage_num)
{
	enemy_angry = true;
	m_vHealth -= damage_num;

	knockback_flag = true;
}

VECTOR EnemyBase::Move(VECTOR pos1, VECTOR Pos2)
{
	// 敵からプレイヤーへのベクトルを求める
	v1.x = pos1.x - Pos2.x;
	v1.y = pos1.y - Pos2.y;
	v1.z = pos1.z - Pos2.z;


	// 上記ベクトルと速度から進行方向のどちら側にプレイヤーがいるか調べる
	float fCrossZ;
	VECTOR vSpd; //敵の移動速度
	vSpd.x = cosf(DEG_TO_RAD(m_fRot.y));
	vSpd.y = sinf(DEG_TO_RAD(m_fRot.y));
	vSpd.z = sinf(DEG_TO_RAD(m_fRot.y));
	fCrossZ = v1.x * vSpd.z - v1.z * vSpd.x;


	// 回転する方向を決める
	if (fCrossZ < 0.0f)
		m_fRot.y += -5.0f;
	else if (fCrossZ >= 0.0f)
		m_fRot.y += 5.0f;
	// 速度を回転させる
	vSpd.x = cosf(DEG_TO_RAD(m_fRot.y));
	vSpd.z = sinf(DEG_TO_RAD(m_fRot.y));

	return vSpd;
}

VECTOR EnemyBase::KnockBack( VECTOR Nkockback, float KnockbackPower,float KnockBackPowerY)
{
	Nkockback.x = (Nkockback.x - m_vPos.x) * -KnockbackPower;
	Nkockback.z = (Nkockback.z - m_vPos.z) * -KnockbackPower;
	Nkockback.y = KnockBackPowerY;
	return Nkockback;
}

void EnemyBase::ReflectCollision(VECTOR vAddVec)
{
	// オールゼロなら何もしない
	if (vAddVec.x == 0.0f && vAddVec.y == 0.0f && vAddVec.z == 0.0f) return;

	m_vPos = MV1GetPosition(m_iHndl);
	m_vPos = VAdd(m_vPos, vAddVec);
	MV1SetPosition(m_iHndl, m_vPos);

}

void EnemyBase::DiscoveredExec()
{
	Discovered_flag = true;
}

void EnemyBase::PlayerDiscoveredExec()
{
	if (Discovered_flag == false)
		enemy_angry = true;
}

int EnemyBase::GetStagenumber()
{
	CData& data = CData::get_instance();
	return data.Getstagenumber();
}

