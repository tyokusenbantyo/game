#include "guard.h"
#include <math.h>
#include "../Input/Input.h"

//コンストラクタ
CGuard::CGuard()
{
	//ひとまず初期化
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vRot, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_fRadius = GUARD_RADIUS;
	
}
//デストラクタ
CGuard::~CGuard()
{
	Delete();
	Exit();
}

//初期化
void CGuard::Init()
{
	//ひとまず安全そうな値を入れておく
	Init(VGet(0.0f, 0.0f, 0.0f), VGet(0.0f, 0.0f, 0.0f));
	m_isActive = false;
}

//初期化
void CGuard::Init(VECTOR vPos, VECTOR vRot)
{
	m_vPos = vPos;
	m_vRot = vRot;
	memset(&m_vSpeed, 0, sizeof(VECTOR));
}

//データ関連のロード
void CGuard::Load()
{
}

//データ関連の破棄
void CGuard::Delete()
{
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
}
//終了処理
void CGuard::Exit()
{

}

void CGuard::Step()
{
	if (Input::Mouse::Release(MOUSE_INPUT_RIGHT))
	{
		m_isActive = false;
	}
}

void CGuard::Update()
{
	MV1SetRotationXYZ(m_iHndl, m_vRot);
	MV1SetPosition(m_iHndl, m_vPos);


}

//描画処理
void CGuard::Draw()
{
	
	if (m_isActive)
	{
		DrawFormatString(220, 120, GetColor(255, 255, 255), "m_isActive:true", true);
		DrawSphere3D(m_vPos, GUARD_RADIUS, 8, GetColor(0, 255, 0), GetColor(255, 255, 255), false);
	}
	else
	{
		DrawFormatString(220, 120, GetColor(255, 255, 255), "m_isActive:false", true);
	}
}

bool CGuard::RequestPlayerGuard(const VECTOR& vPos, const VECTOR& Grdrot)
{
	m_vPos = vPos;
	//DrawFormatString(50, 120, GetColor(255, 255, 255), "m_vPos:%f", m_vPos);
	m_isActive = true;
	Guard_Rot = Grdrot;
	m_vPos = VAdd(m_vPos, Grdrot);
	return true;
}

void CGuard::HitCalc()
{
	m_isActive = false;
}
