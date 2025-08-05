#include "math.h"
#include "Material_skull.h"

CMaterial_skull::CMaterial_skull()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_fRadius = MATERIALRADIUS;
	m_isActive = false;
	baunceflag = false;
	Material_kinds = MATERIAL_SKULL;
}

//デストラクタ
CMaterial_skull::~CMaterial_skull()
{
	//本来は必要ないけど、念のため
	Exit();
}

//初期化
void CMaterial_skull::Init()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	memset(&m_fRot, 0, sizeof(VECTOR));
}

//終了処理
void CMaterial_skull::Exit()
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
void CMaterial_skull::Load(int modelhndl)
{
	if (m_iHndl == -1)
	{
		m_iHndl = MV1DuplicateModel(modelhndl);
		MV1SetScale(m_iHndl, VGet(0.04f, 0.04f, 0.04f));
	}
}

//描画処理
void CMaterial_skull::Draw()
{
	if (m_isActive)
	{

		MV1DrawModel(m_iHndl);
	}
}

//毎フレーム呼ぶ処理
void CMaterial_skull::Step()
{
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
