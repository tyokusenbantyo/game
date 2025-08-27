#include "DxLib.h"
#include "shot4.h"
#include "../Input/Input.h"

CShot4::CShot4()
{
	//ひとまず初期化しておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	Damage = SHOTMAXDAMAGE[3];
	m_iHndl = -1;
	m_isActive = false;
	Hitfield = false;
	m_GroundfRadius = GROUND_RADIUS;
	m_NPCRadius = NPC_RADIUS;
	gravity = 0.0f;
	MaxRemaining_time = 60.0f;		//落ちた素材が残り続ける時間
	ShotKind = PLAYER_SHOT_ROBO;
}

//デストラクタ
CShot4::~CShot4()
{
	//本来は必要ないけど、念のため
	Exit();
}

//初期化
void CShot4::Init()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_isActive = false;
	gravity = 0.0f;
}

//終了処理
void CShot4::Exit()
{
	//モデルハンドル解放
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
}

//データロード
void CShot4::Load(int modelHndl)
{
	m_iHndl = MV1DuplicateModel(modelHndl);
		MV1SetScale(m_iHndl, VGet(0.04f, 0.04f, 0.04f));
}

//描画処理
void CShot4::Draw()
{

	if (m_isActive)
	{
		//座標更新
		MV1SetPosition(m_iHndl, m_vPos);
		MV1DrawModel(m_iHndl);
	}
}

//毎フレーム呼ぶ処理
void CShot4::Step()
{
	if (materiallevel >= 3)
	{
		MaxRemaining_time = 180.0f;
	}

	ShotMove();
	
}

void CShot4::PlayerHitCalc()
{
	if (materiallevel >= 3 && Hitfield == true)
	{
		m_isActive = false;
		GSpeed = 0.0f;
	}
}