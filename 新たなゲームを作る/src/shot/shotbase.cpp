#include "shotbase.h"

CShotBase::CShotBase()
{

}


//リクエスト
bool CShotBase::RequestShot(const VECTOR& vPos, const VECTOR& vSpeed, float angle)
{
	//すでに発射されている
	if (m_isActive)return false;
	bulletangle = angle;
	m_vPos = vPos;
	m_vSpeed = vSpeed;
	m_isActive = true;
	CSoundManager::Play(CSoundManager::SOUNDID_SE_THROW, CSoundManager::TYPE_SE);
	return true;
}

void CShotBase::HitCalc()
{
	m_isActive = false;
	GSpeed = 0.0f;
}

void CShotBase::ReflectCollision(VECTOR vAddVec)
{
	// オールゼロなら何もしない
	if (vAddVec.x == 0.0f && vAddVec.y == 0.0f && vAddVec.z == 0.0f) return;
	m_vPos = MV1GetPosition(m_iHndl);
	m_vPos = VAdd(m_vPos, vAddVec);
	MV1SetPosition(m_iHndl, m_vPos);
	gravity = 0.0f;	// とりあえず物体にぶつかったら重力を0に
}

void CShotBase::ShotMove()
{
	Hitfield = GetHitfield;

	if (!m_isActive)return;

	if (Hitfield == false)
	{
		GSpeed += 0.1f;
		m_vPos.y -= (gravity + GSpeed);
		gravity = 0.05f;
	}
	else
	{
		GSpeed = 0.0f;
		Remaining_time += 0.6f;
	}
	//座標に速度を加算
	if (Hitfield == false)
	{
		m_vPos = VAdd(m_vPos, m_vSpeed);
	}

	if (Remaining_time >= MaxRemaining_time)
	{
		m_isActive = false;
		Remaining_time = 0.0f;
	}
}