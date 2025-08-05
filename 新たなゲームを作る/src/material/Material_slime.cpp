#include "math.h"
#include "Material_slime.h"


CMaterial_slime::CMaterial_slime()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = MATERIALRADIUS;
	m_isActive = false;
	baunceflag = false;
	Material_kinds = MATERIAL_SLIME;
}

//デストラクタ
CMaterial_slime::~CMaterial_slime()
{
	//本来は必要ないけど、念のため
	Exit();
}

//初期化
void CMaterial_slime::Init()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	memset(&m_fRot, 0, sizeof(VECTOR));
}

//終了処理
void CMaterial_slime::Exit()
{
	//モデルハンドル解放
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
	m_isActive = false;
	baunceflag = false;
}

//データロード
void CMaterial_slime::Load(int modelhndl)
{
	if (m_iHndl == -1)
	{
		m_iHndl = MV1DuplicateModel(modelhndl);
		MV1SetScale(m_iHndl, VGet(0.04f, 0.04f, 0.04f));
	}
}

//描画処理
void CMaterial_slime::Draw()
{
	if (m_isActive)
	{
		MV1DrawModel(m_iHndl);
	}
}

//毎フレーム呼ぶ処理
void CMaterial_slime::Step()
{
	//素材が跳ねる挙動用の処理
	if (baunceflag == true)
	{
		m_vPos.y += 2.0f;
		Gspeed += 0.2f;
		m_vPos.y -= (gravity + Gspeed);
	}
	if (GetHitfield)
	{
		baunceflag = false;
		Gspeed = 0.0f;
	}
	
	m_fRot.y += 0.02f;
	//座標更新
	MV1SetRotationXYZ(m_iHndl, VGet(0.0f, m_fRot.y, 0.0f));
	MV1SetPosition(m_iHndl, m_vPos);
}