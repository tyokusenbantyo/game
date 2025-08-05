#include "DxLib.h"
#include "enemyshot.h"


CEnemyShot::CEnemyShot()
{
	//ひとまず初期化しておく
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	Damage = ENEMY_SHOTMAXDAMAGE;
	m_iHndl = -1;
	m_isActive = false;
	Hitfield = false;
	m_GroundfRadius = GROUND_RADIUS;
	m_NPCRadius = NPC_RADIUS;
	gravity = 0.0f;
	MaxRemaining_time = 60.0f;		//落ちた素材が残り続ける時間
	bulletangle = -1;
	ShotKind = ENEMY_SHOT_SKULL;
}

//デストラクタ
CEnemyShot::~CEnemyShot()
{
	//本来は必要ないけど、念のため
	Exit();
}

//初期化
void CEnemyShot::Init()
{
	memset(&m_vPos, 0, sizeof(VECTOR));
	memset(&m_vSpeed, 0, sizeof(VECTOR));
	m_iHndl = -1;
	m_isActive = false;
	gravity = 0.0f;
}

//終了処理
void CEnemyShot::Exit()
{
	//モデルハンドル解放
	if (m_iHndl != -1)
	{
		MV1DeleteModel(m_iHndl);
		m_iHndl = -1;
	}
}

//データロード
void CEnemyShot::Load(int modelHndl)
{
	if (m_iHndl == -1)
	{
		m_iHndl = MV1DuplicateModel(modelHndl);
		MV1SetScale(m_iHndl, VGet(2.0f, 2.0f, 2.0f));
	}
}

//描画処理
void CEnemyShot::Draw()
{
	if (m_isActive)
	{
		//座標更新
		MV1SetRotationXYZ(m_iHndl, VGet(0.0f, bulletangle+angle_correction, 0.0f));
		MV1SetPosition(m_iHndl, m_vPos);
		MV1DrawModel(m_iHndl);
	}
}

//毎フレーム呼ぶ処理
void CEnemyShot::Step()
{
	ShotMove();
}

void CEnemyShot::PlayerHitCalc()
{
		m_isActive = false;
		GSpeed = 0.0f;
		CSoundManager::Play(CSoundManager::SOUNDID_SE_MATERRIAL_ATTACK, CSoundManager::TYPE_SE);
}