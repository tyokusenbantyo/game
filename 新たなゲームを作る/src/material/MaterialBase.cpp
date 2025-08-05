#include "MaterialBase.h"
#include "../system/Data.h"

CMaterialBase::CMaterialBase()
{

}

bool CMaterialBase::RequestMaterial (const VECTOR& vPos, const VECTOR& vSpeed)
{
	//‚·‚Å‚É”­ŽË‚³‚ê‚Ä‚¢‚é
	if (m_isActive)return false;

	m_vPos = vPos;
	m_vSpeed = vSpeed;
	m_isActive = true;
	baunceflag = true;

	MV1SetPosition(m_iHndl, m_vPos);
	return true;
}

void CMaterialBase::ReflectCollision(VECTOR vAddVec)
{
	// ƒI[ƒ‹ƒ[ƒ‚È‚ç‰½‚à‚µ‚È‚¢
	if (vAddVec.x == 0.0f && vAddVec.y == 0.0f && vAddVec.z == 0.0f) return;

	m_vPos = MV1GetPosition(m_iHndl);
	m_vPos = VAdd(m_vPos, vAddVec);
	MV1SetPosition(m_iHndl, m_vPos);

}

void CMaterialBase::PlayerHitCalc()
{
	if (baunceflag == false)
	{
		m_isActive = false;
		baunceflag = false;
	}	
}

void CMaterialBase::MagnetHitCalc(VECTOR playerpos)
{
	if (MaterialLevel >= 2)
	{
		if (playerpos.x != m_vPos.x)
		{
			m_vSpeed.x = (playerpos.x - m_vPos.x) / 20;
			m_vPos.x += m_vSpeed.x;
		}
		if (playerpos.y != m_vPos.y)
		{
			m_vSpeed.y = (playerpos.y - m_vPos.y) / 20;
			m_vPos.y += m_vSpeed.y;
		}
		if (playerpos.z != m_vPos.z)
		{
			m_vSpeed.z = (playerpos.z - m_vPos.z) / 20;
			m_vPos.z += m_vSpeed.z;
		}
	}
}

void CMaterialBase::SetMaterialLevel()
{
	CData& data = CData::get_instance();
	MaterialLevel = data.GetPlayerLevel(data.CARD_MATERIAL);
}