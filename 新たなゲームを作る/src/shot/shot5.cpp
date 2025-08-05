#include "DxLib.h"
#include "shot5.h"
#include "../Input/Input.h"

CShot5::CShot5()
{
	//ひとまず初期化しておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_isActive = false;
	Hitfield = false;
	m_GroundfRadius = GROUND_RADIUS;
	m_NPCRadius = NPC_RADIUS;
	gravity = 0.0f;
	MaxRemaining_time = 60.0f;		//落ちた素材が残り続ける時間
}

//デストラクタ
CShot5::~CShot5()
{
	//本来は必要ないけど、念のため
	Exit();
}

//初期化
void CShot5::Init()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_isActive = false;
	gravity = 0.0f;
}

//終了処理
void CShot5::Exit()
{
	//モデルハンドル解放
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
}

//データロード
void CShot5::Load(int iMdlHndl)
{
	if (m_iHndl == -1)
	{
		m_iHndl = MV1DuplicateModel(iMdlHndl);
		MV1SetScale(m_iHndl, VGet(0.04f, 0.04f, 0.04f));
	}
}

//描画処理
void CShot5::Draw()
{

	if (m_isActive)
	{
		//座標更新
		MV1SetPosition(m_iHndl, m_vPos);
		MV1DrawModel(m_iHndl);
		//DrawSphere3D(m_vPos, GROUND_RADIUS, 8, GetColor(255, 0, 0), GetColor(255, 255, 255), false);
		//DrawSphere3D(m_vPos, NPC_RADIUS, 8, GetColor(255, 0, 0), GetColor(255, 255, 255), false);
	}
}

//毎フレーム呼ぶ処理
void CShot5::Step(bool GetHitfield)
{
	if (materiallevel >= 3)
	{
		MaxRemaining_time = 180.0f;
	}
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


	//一定速度を超えたら消す
	/*float fLength = 500.0f;
	if (m_vPos.x > fLength || m_vPos.x < -fLength
		|| m_vPos.z > fLength || m_vPos.z < -fLength)
	{
		m_isActive = false;
	}*/
	if (Remaining_time >= MaxRemaining_time)
	{
		m_isActive = false;
		Remaining_time = 0.0f;
	}
}

//リクエスト
bool CShot5::RequestShot(const VECTOR& vPos, const VECTOR& vSpeed, float SE_size)
{
	//すでに発射されている
	if (m_isActive)return false;

	m_vPos = vPos;
	m_vSpeed = vSpeed;
	m_isActive = true;
	CSoundManager::Play(CSoundManager::SOUNDID_SE_THROW);
	CSoundManager::SetVolume(CSoundManager::SOUNDID_SE_THROW, SE_size);
	return true;
}

void CShot5::HitCalc()
{

	m_isActive = false;
	GSpeed = 0.0f;

}

void CShot5::ReflectCollision(VECTOR vAddVec)
{
	// オールゼロなら何もしない
	if (vAddVec.x == 0.0f && vAddVec.y == 0.0f && vAddVec.z == 0.0f) return;
	m_vPos = MV1GetPosition(m_iHndl);
	m_vPos = VAdd(m_vPos, vAddVec);
	MV1SetPosition(m_iHndl, m_vPos);
	gravity = 0.0f;	// とりあえず物体にぶつかったら重力を0に
}

void CShot5::PlayerHitCalc(int Materiallevel)
{
	materiallevel = Materiallevel;
	if (materiallevel >= 3 && Hitfield == true)
	{
		m_isActive = false;
		GSpeed = 0.0f;
	}
}