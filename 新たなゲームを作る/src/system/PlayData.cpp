#include "PlayData.h"

CPlayData* CPlayData::DataInstance = nullptr;
CPlayData::CPlayData()
{
	for (int index = 0; index < Max_Mode_num; index++)
	{
		material_num[index] = 0.0f;
	}
	m_fAttackknockback_power = 0.0f;

	m_fAttackforwardspeed = 0.0f;
}

CPlayData::~CPlayData()
{
	for (int index = 0; index < Max_Mode_num; index++)
	{
		material_num[index] = 0.0f;
	}
	m_fAttackknockback_power = 0.0f;
	m_fAttackforwardspeed = 0.0f;
}